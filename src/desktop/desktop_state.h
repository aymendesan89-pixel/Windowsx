#ifndef WINDOWSX_DESKTOP_STATE_H
#define WINDOWSX_DESKTOP_STATE_H

#define WX_MENU_ITEMS 5

typedef enum {
    WX_SCREEN_DESKTOP = 0,
    WX_SCREEN_START_MENU = 1
} WxScreen;

typedef enum {
    WX_KEY_UP,
    WX_KEY_DOWN,
    WX_KEY_CONFIRM,
    WX_KEY_CANCEL,
    WX_KEY_START
} WxKey;

typedef struct {
    WxScreen screen;
    unsigned int selected_item;
    int running;
} WxDesktopState;

void wx_desktop_init(WxDesktopState *state);
void wx_desktop_handle_key(WxDesktopState *state, WxKey key);
const char *wx_desktop_menu_label(unsigned int index);

#endif
