#ifndef WINDOWSX_BROWSER_H
#define WINDOWSX_BROWSER_H
typedef struct {
    char address[128];
    char status[96];
    const char *keys;
    unsigned int key_selection;
} WxWindowsBrowser;
void wx_browser_init(WxWindowsBrowser *browser);
void wx_browser_move(WxWindowsBrowser *browser,int delta);
void wx_browser_type(WxWindowsBrowser *browser);
void wx_browser_backspace(WxWindowsBrowser *browser);
void wx_browser_go(WxWindowsBrowser *browser);
#endif
