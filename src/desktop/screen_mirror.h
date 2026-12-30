#ifndef WINDOWSX_SCREEN_MIRROR_H
#define WINDOWSX_SCREEN_MIRROR_H

#include <stddef.h>

#define WX_MIRROR_REQUEST_CAP 2048

typedef struct {
    char pair_code[7];
    int server_socket;
    int client_socket;
    int network_ready;
    int paired;
    unsigned int client_polls;
    size_t request_used;
    int request_expected;
    char request[WX_MIRROR_REQUEST_CAP];
} WxScreenMirror;

void wx_screen_mirror_init(WxScreenMirror *mirror);
int wx_screen_mirror_start(WxScreenMirror *mirror);
void wx_screen_mirror_poll(WxScreenMirror *mirror);
void wx_screen_mirror_shutdown(WxScreenMirror *mirror);

#endif
