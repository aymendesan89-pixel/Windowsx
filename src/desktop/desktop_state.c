#include "desktop_state.h"
static const char *const menu_labels[WX_MENU_ITEMS] = {
    "File Manager", "Media Center", "Text Editor",
    "System Settings", "About WINDOWS X", "Windows EXE Apps", "WINDOWS Browser", "PS3 Screen Mirror"
};
static const WxScreen menu_screens[WX_MENU_ITEMS] = {
    WX_SCREEN_FILE_MANAGER, WX_SCREEN_MEDIA_CENTER, WX_SCREEN_TEXT_EDITOR,
    WX_SCREEN_SETTINGS, WX_SCREEN_ABOUT, WX_SCREEN_WINDOWS_APPS, WX_SCREEN_BROWSER,
    WX_SCREEN_MIRROR
};
void wx_desktop_init(WxDesktopState *state) {
    if (!state) return;
    state->screen = WX_SCREEN_DESKTOP;
    state->selected_item = 0;
    state->desktop_selection = 0;
    state->running = 1;
}
void wx_desktop_handle_key(WxDesktopState *state, WxKey key) {
    if (!state || !state->running) return;
    if (key == WX_KEY_START) {
        if (state->screen == WX_SCREEN_START_MENU) state->screen = WX_SCREEN_DESKTOP;
        else if (state->screen == WX_SCREEN_DESKTOP) state->screen = WX_SCREEN_START_MENU;
        else state->screen = WX_SCREEN_DESKTOP;
        return;
    }
    if (state->screen == WX_SCREEN_START_MENU) {
        if (key == WX_KEY_UP) state->selected_item = (state->selected_item + WX_MENU_ITEMS - 1) % WX_MENU_ITEMS;
        else if (key == WX_KEY_DOWN) state->selected_item = (state->selected_item + 1) % WX_MENU_ITEMS;
        else if (key == WX_KEY_CONFIRM) state->screen = menu_screens[state->selected_item];
        else if (key == WX_KEY_CANCEL) state->screen = WX_SCREEN_DESKTOP;
        return;
    }
    if (state->screen == WX_SCREEN_DESKTOP) {
        if (key == WX_KEY_LEFT) state->desktop_selection = (state->desktop_selection + 4) % 5;
        else if (key == WX_KEY_RIGHT) state->desktop_selection = (state->desktop_selection + 1) % 5;
        else if (key == WX_KEY_CONFIRM) {
            state->selected_item = state->desktop_selection;
            state->screen = menu_screens[state->desktop_selection];
        }
        return;
    }
    if (key == WX_KEY_CANCEL) state->screen = WX_SCREEN_DESKTOP;
}
const char *wx_desktop_menu_label(unsigned int index) {
    if (index >= WX_MENU_ITEMS) return "Unknown";
    return menu_labels[index];
}
const char *wx_desktop_screen_title(WxScreen screen) {
    switch (screen) {
        case WX_SCREEN_FILE_MANAGER: return "File Manager";
        case WX_SCREEN_MEDIA_CENTER: return "Media Center";
        case WX_SCREEN_TEXT_EDITOR: return "Text Editor";
        case WX_SCREEN_SETTINGS: return "System Settings";
        case WX_SCREEN_ABOUT: return "About WINDOWS X";
        case WX_SCREEN_WINDOWS_APPS: return "Windows EXE Apps";
        case WX_SCREEN_BROWSER: return "WINDOWS Browser";
        case WX_SCREEN_MIRROR: return "PS3 Screen Mirror";
        default: return "WINDOWS X Desktop";
    }
}