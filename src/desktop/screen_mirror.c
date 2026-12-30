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
#define WX_CLIENT_TIMEOUT_POLLS 600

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
    if (*p < '0' || *p > '9') return -1;
    return atoi(p);
}

static void reset_client(WxScreenMirror *mirror) {
    if (mirror->client_socket >= 0) {
        shutdown(mirror->client_socket, SHUT_RDWR);
        close(mirror->client_socket);
    }
    mirror->client_socket = -1;
    mirror->client_polls = 0;
    mirror->request_used = 0;
    mirror->request_expected = -1;
    mirror->request[0] = 0;
}

static void process_request(WxScreenMirror *mirror) {
    int client = mirror->client_socket;
    char *code;
    if (strncmp(mirror->request, "POST /pair ", 11) == 0) {
        code = strstr(mirror->request, "\"code\"");
        if (code) code = strchr(code, ':');
        if (code) {
            const char *quote = strchr(code, '"');
            if (quote) {
                int valid = 1;
                int i;
                char supplied[7] = {0};
                ++quote;
                for (i = 0; i < 6; ++i) {
                    if (quote[i] < '0' || quote[i] > '9') {
                        valid = 0;
                        break;
                    }
                    supplied[i] = quote[i];
                }
                if (valid && quote[6] == '"' &&
                    strcmp(supplied, mirror->pair_code) == 0) {
                    mirror->paired = 1;
                    reply(client, 200, "OK", "application/json",
                          "{\"paired\":true,\"stream\":false}");
                } else {
                    reply(client, 403, "Forbidden", "application/json",
                          "{\"paired\":false}");
                }
            } else {
                reply(client, 400, "Bad Request", "application/json",
                      "{\"error\":\"invalid code\"}");
            }
        } else {
            reply(client, 400, "Bad Request", "application/json",
                  "{\"error\":\"missing code\"}");
        }
    } else if (strncmp(mirror->request, "GET /stream.mjpg ", 17) == 0) {
        if (!mirror->paired) {
            reply(client, 403, "Forbidden", "application/json",
                  "{\"error\":\"pair first\"}");
        } else {
            reply(client, 503, "Service Unavailable", "application/json",
                  "{\"error\":\"video capture source is not implemented\"}");
        }
    } else {
        reply(client, 404, "Not Found", "text/plain", "Not found.");
    }
    reset_client(mirror);
}

void wx_screen_mirror_init(WxScreenMirror *mirror) {
    unsigned int seed;
    if (!mirror) return;
    memset(mirror, 0, sizeof(*mirror));
    mirror->server_socket = -1;
    mirror->client_socket = -1;
    mirror->request_expected = -1;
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
    if (setsockopt(mirror->server_socket, SOL_SOCKET, SO_NBIO,
                   &option, sizeof(option)) < 0) return 0;
    return 1;
}

void wx_screen_mirror_poll(WxScreenMirror *mirror) {
    if (!mirror || mirror->server_socket < 0) return;

    if (mirror->client_socket < 0) {
        int client = accept(mirror->server_socket, NULL, NULL);
        if (client < 0) return;
        mirror->client_socket = client;
        mirror->client_polls = 0;
        mirror->request_used = 0;
        mirror->request_expected = -1;
        mirror->request[0] = 0;
        {
            int nonblocking = 1;
            if (setsockopt(client, SOL_SOCKET, SO_NBIO,
                           &nonblocking, sizeof(nonblocking)) < 0) {
                reset_client(mirror);
                return;
            }
        }
    }

    mirror->client_polls++;
    if (mirror->client_polls > WX_CLIENT_TIMEOUT_POLLS) {
        reset_client(mirror);
        return;
    }

    if (mirror->request_used + 1 < sizeof(mirror->request)) {
        ssize_t n = recv(mirror->client_socket,
                         mirror->request + mirror->request_used,
                         sizeof(mirror->request) - mirror->request_used - 1, 0);
        if (n == 0) {
            reset_client(mirror);
            return;
        }
        if (n > 0) {
            char *end;
            mirror->request_used += (size_t)n;
            mirror->request[mirror->request_used] = 0;
            end = strstr(mirror->request, "\r\n\r\n");
            if (end && mirror->request_expected < 0) {
                int body_start = (int)(end + 4 - mirror->request);
                int length = content_length(mirror->request);
                if (length < 0 || body_start + length >= (int)sizeof(mirror->request)) {
                    reply(mirror->client_socket, 400, "Bad Request",
                          "text/plain", "Invalid request size.");
                    reset_client(mirror);
                    return;
                }
                mirror->request_expected = body_start + length;
            }
            if (mirror->request_expected >= 0 &&
                mirror->request_used >= (size_t)mirror->request_expected) {
                process_request(mirror);
            }
        }
    } else {
        reply(mirror->client_socket, 413, "Payload Too Large",
              "text/plain", "Request too large.");
        reset_client(mirror);
    }
}

void wx_screen_mirror_shutdown(WxScreenMirror *mirror) {
    if (!mirror) return;
    reset_client(mirror);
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
