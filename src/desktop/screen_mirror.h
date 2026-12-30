#ifndef WINDOWSX_SCREEN_MIRROR_H
#define WINDOWSX_SCREEN_MIRROR_H
typedef struct {
    char pair_code[7];
    int server_socket;
    int network_ready;
    int paired;
} WxScreenMirror;
void wx_screen_mirror_init(WxScreenMirror *mirror);
int wx_screen_mirror_start(WxScreenMirror *mirror);
void wx_screen_mirror_poll(WxScreenMirror *mirror);
void wx_screen_mirror_shutdown(WxScreenMirror *mirror);
#endif
