#ifndef WINDOWSX_DESKTOP_STATE_H
#define WINDOWSX_DESKTOP_STATE_H
#define WX_MENU_ITEMS 8
typedef enum {
    WX_SCREEN_DESKTOP = 0,
    WX_SCREEN_START_MENU = 1,
    WX_SCREEN_FILE_MANAGER = 2,
    WX_SCREEN_MEDIA_CENTER = 3,
    WX_SCREEN_TEXT_EDITOR = 4,
    WX_SCREEN_SETTINGS = 5,
    WX_SCREEN_ABOUT = 6,
    WX_SCREEN_WINDOWS_APPS = 7,
    WX_SCREEN_BROWSER = 8,
    WX_SCREEN_MIRROR = 9
} WxScreen;
typedef enum {
    WX_KEY_UP, WX_KEY_DOWN, WX_KEY_LEFT, WX_KEY_RIGHT,
    WX_KEY_CONFIRM, WX_KEY_CANCEL, WX_KEY_START
} WxKey;
typedef struct {
    WxScreen screen;
    unsigned int selected_item;
    unsigned int desktop_selection;
    int running;
} WxDesktopState;
void wx_desktop_init(WxDesktopState *state);
void wx_desktop_handle_key(WxDesktopState *state, WxKey key);
const char *wx_desktop_menu_label(unsigned int index);
const char *wx_desktop_screen_title(WxScreen screen);
#endif