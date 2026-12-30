#ifndef WINDOWSX_SCREEN_MIRROR_H
#define WINDOWSX_SCREEN_MIRROR_H
typedef struct {
    char pair_code[7];
} WxScreenMirror;
void wx_screen_mirror_init(WxScreenMirror *mirror);
#endif
