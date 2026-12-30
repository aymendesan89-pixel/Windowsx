#include "screen_mirror.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <net/net.h>
#include <net/socket.h>
#include <netinet/in.h>

#define WX_MIRROR_PORT 8765
#define WX_REQUEST_CAP 2048

static int send_all(int fd, const char *data, size_t length) {
    size_t sent = 0;
    while (sent < length) {
        ssize_t n = send(fd, data + sent, length - sent, 0);
        if (n <= 0) return 0;
        sent += (size_t)n;
    }
    return 1;
}
static void reply(int fd, int status, const char *reason,
                  const char *type, const char *body) {
    char header[512];
    int body_len = (int)strlen(body);
    int n = snprintf(header, sizeof(header),
        "HTTP/1.1 %d %s\r\nContent-Type: %s\r\nContent-Length: %d\r\n"
        "Connection: close\r\nAccess-Control-Allow-Origin: *\r\n\r\n",
        status, reason, type, body_len);
    if (n > 0 && (size_t)n < sizeof(header)) {
        send_all(fd, header, (size_t)n);
        send_all(fd, body, (size_t)body_len);
    }
}
static int content_length(const char *request) {
    const char *p = strstr(request, "Content-Length:");
    if (!p) p = strstr(request, "content-length:");
    if (!p) return 0;
    p += 15;
    while (*p == ' ' || *p == '\t') ++p;
    return atoi(p);
}
static int read_request(int fd, char *buffer, size_t capacity) {
    size_t used = 0;
    int expected = -1;
    while (used + 1 < capacity) {
        ssize_t n = recv(fd, buffer + used, capacity - used - 1, 0);
        if (n <= 0) return 0;
        used += (size_t)n;
        buffer[used] = 0;
        char *end = strstr(buffer, "\r\n\r\n");
        if (end && expected < 0) {
            int body_start = (int)(end + 4 - buffer);
            expected = body_start + content_length(buffer);
            if (expected > (int)capacity - 1) return 0;
        }
        if (expected >= 0 && used >= (size_t)expected) return 1;
        if (!end && used > 1536) return 0;
    }
    return 0;
}
void wx_screen_mirror_init(WxScreenMirror *mirror) {
    unsigned int seed;
    if (!mirror) return;
    memset(mirror, 0, sizeof(*mirror));
    mirror->server_socket = -1;
    seed = (unsigned int)time(NULL) ^ (unsigned int)getpid();
    srand(seed);
    snprintf(mirror->pair_code, sizeof(mirror->pair_code), "%06u",
             100000U + (unsigned int)(rand() % 900000));
}
int wx_screen_mirror_start(WxScreenMirror *mirror) {
    struct sockaddr_in address;
    int option = 1;
    if (!mirror) return 0;
    if (netInitialize() < 0) return 0;
    mirror->network_ready = 1;
    mirror->server_socket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (mirror->server_socket < 0) return 0;
    memset(&address, 0, sizeof(address));
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = htonl(INADDR_ANY);
    address.sin_port = htons(WX_MIRROR_PORT);
    setsockopt(mirror->server_socket, SOL_SOCKET, SO_REUSEADDR,
               &option, sizeof(option));
    if (bind(mirror->server_socket, (struct sockaddr *)&address,
             sizeof(address)) < 0) return 0;
    if (listen(mirror->server_socket, 4) < 0) return 0;
    setsockopt(mirror->server_socket, SOL_SOCKET, SO_NBIO,
               &option, sizeof(option));
    return 1;
}
void wx_screen_mirror_poll(WxScreenMirror *mirror) {
    int client;
    char request[WX_REQUEST_CAP];
    if (!mirror || mirror->server_socket < 0) return;
    client = accept(mirror->server_socket, NULL, NULL);
    if (client < 0) return;
    {
        int blocking = 0;
        setsockopt(client, SOL_SOCKET, SO_NBIO, &blocking, sizeof(blocking));
    }
    if (!read_request(client, request, sizeof(request))) {
        reply(client, 400, "Bad Request", "text/plain", "Invalid request.");
    } else if (strncmp(request, "POST /pair ", 11) == 0) {
        char *code = strstr(request, "\"code\"");
        if (code) code = strchr(code, ':');
        if (code) {
            char supplied[7] = {0};
            const char *quote = strchr(code, '"');
            if (quote) {
                ++quote;
                memcpy(supplied, quote, 6);
                if (strcmp(supplied, mirror->pair_code) == 0) {
                    mirror->paired = 1;
                    reply(client, 200, "OK", "application/json",
                          "{\"paired\":true,\"stream\":false}");
                } else {
                    reply(client, 403, "Forbidden", "application/json",
                          "{\"paired\":false}");
                }
            } else reply(client, 400, "Bad Request", "application/json",
                         "{\"error\":\"missing code\"}");
        } else reply(client, 400, "Bad Request", "application/json",
                     "{\"error\":\"missing code\"}");
    } else if (strncmp(request, "GET /stream.mjpg ", 17) == 0) {
        reply(client, 503, "Service Unavailable", "application/json",
              "{\"error\":\"video capture source is not implemented\"}");
    } else reply(client, 404, "Not Found", "text/plain", "Not found.");
    shutdown(client, SHUT_RDWR);
    close(client);
}
void wx_screen_mirror_shutdown(WxScreenMirror *mirror) {
    if (!mirror) return;
    if (mirror->server_socket >= 0) {
        shutdown(mirror->server_socket, SHUT_RDWR);
        close(mirror->server_socket);
        mirror->server_socket = -1;
    }
    if (mirror->network_ready) {
        netDeinitialize();
        mirror->network_ready = 0;
    }
}
