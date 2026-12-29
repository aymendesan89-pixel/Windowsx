#include "desktop_state.h"

static const char *const menu_labels[WX_MENU_ITEMS] = {
    "File Manager",
    "Media Center",
    "Text Editor",
    "System Settings",
    "About WINDOWS X"
};

void wx_desktop_init(WxDesktopState *state)
{
    if (state == 0) {
        return;
    }

    state->screen = WX_SCREEN_DESKTOP;
    state->selected_item = 0;
    state->running = 1;
}

void wx_desktop_handle_key(WxDesktopState *state, WxKey key)
{
    if (state == 0 || state->running == 0) {
        return;
    }

    if (key == WX_KEY_START) {
        state->screen = (state->screen == WX_SCREEN_START_MENU)
            ? WX_SCREEN_DESKTOP
            : WX_SCREEN_START_MENU;
        return;
    }

    if (state->screen != WX_SCREEN_START_MENU) {
        return;
    }

    if (key == WX_KEY_UP) {
        if (state->selected_item == 0) {
            state->selected_item = WX_MENU_ITEMS - 1;
        } else {
            state->selected_item--;
        }
    } else if (key == WX_KEY_DOWN) {
        state->selected_item = (state->selected_item + 1) % WX_MENU_ITEMS;
    } else if (key == WX_KEY_CANCEL) {
        state->screen = WX_SCREEN_DESKTOP;
    }
}

const char *wx_desktop_menu_label(unsigned int index)
{
    if (index >= WX_MENU_ITEMS) {
        return "Unknown";
    }

    return menu_labels[index];
}
