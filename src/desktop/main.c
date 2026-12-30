#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <malloc.h>
#include <unistd.h>
#include <sys/process.h>
#include <sysutil/sysutil.h>
#include <io/pad.h>
#include <rsx/rsx.h>
#include "desktop_state.h"
#include "rsxutil.h"
#include "draw.h"
#include "file_manager.h"
#include "text_editor.h"
#include "media_center.h"
#include "settings.h"
#include "windows_apps.h"
#include "windows_browser.h"

SYS_PROCESS_PARAM(1001, 0x100000);
static volatile int wx_running = 1;
static void wx_exit_callback(u64 status, u64 param, void *userdata) {
    (void)param; (void)userdata;
    if (status == SYSUTIL_EXIT_GAME) wx_running = 0;
}
static WxFileManager wx_file_manager;
static WxTextEditor wx_editor;
static WxMediaCenter wx_media;
static WxSettings wx_settings;
static WxWindowsApps wx_apps;
static WxWindowsBrowser wx_browser;
static void wx_render(const WxDesktopState *state) {
    u32 *pixels = wx_video_framebuffer();
    if (state->screen == WX_SCREEN_DESKTOP || state->screen == WX_SCREEN_START_MENU) {
        wx_draw_desktop(pixels, wx_width, wx_height,
                        state->screen == WX_SCREEN_START_MENU ? state->selected_item : state->desktop_selection,
                        state->screen == WX_SCREEN_START_MENU);
    } else if (state->screen == WX_SCREEN_FILE_MANAGER) {
        wx_draw_file_manager(pixels, wx_width, wx_height, &wx_file_manager);
    } else if (state->screen == WX_SCREEN_MEDIA_CENTER) {
        wx_draw_media_center(pixels, wx_width, wx_height, &wx_media);
    } else if (state->screen == WX_SCREEN_TEXT_EDITOR) {
        wx_draw_text_editor(pixels, wx_width, wx_height, &wx_editor);
    } else if (state->screen == WX_SCREEN_SETTINGS) {
        wx_draw_settings(pixels, wx_width, wx_height, &wx_settings);
    } else if (state->screen == WX_SCREEN_WINDOWS_APPS) {
        wx_draw_windows_apps(pixels, wx_width, wx_height, &wx_apps);
    } else if (state->screen == WX_SCREEN_BROWSER) {
        wx_draw_browser(pixels, wx_width, wx_height, &wx_browser);
    } else {
        wx_draw_app(pixels, wx_width, wx_height, wx_desktop_screen_title(state->screen));
    }
    if (state->screen != WX_SCREEN_SETTINGS) wx_settings_apply(&wx_settings, pixels, wx_width, wx_height);
    wx_video_flip();
}
int main(void) {
    void *host = memalign(1024 * 1024, 0x100000);
    WxDesktopState state;
    padInfo info;
    padData data;
    padData previous;
    if (!host) return 1;
    wx_desktop_init(&state);
    wx_fm_init(&wx_file_manager);
    wx_editor_init(&wx_editor);
    wx_media_init(&wx_media);
    wx_settings_init(&wx_settings);
    wx_apps_init(&wx_apps);
    wx_browser_init(&wx_browser);
    wx_video_init(host, 0x100000);
    ioPadInit(7);
    sysUtilRegisterCallback(SYSUTIL_EVENT_SLOT0, wx_exit_callback, 0);
    memset(&data, 0, sizeof(data));
    memset(&previous, 0, sizeof(previous));
    while (wx_running && state.running) {
        sysUtilCheckCallback();
        if (ioPadGetInfo(&info) == 0) {
            int i;
            for (i = 0; i < MAX_PADS; ++i) {
                if (info.status[i]) {
                    memset(&data, 0, sizeof(data));
                    if (ioPadGetData(i, &data) == 0 && data.len) {
                        if (state.screen == WX_SCREEN_TEXT_EDITOR) {
                            if ((data.BTN_UP && !previous.BTN_UP)) wx_editor_move(&wx_editor, 0, -1);
                            else if ((data.BTN_DOWN && !previous.BTN_DOWN)) wx_editor_move(&wx_editor, 0, 1);
                            else if ((data.BTN_LEFT && !previous.BTN_LEFT)) wx_editor_move(&wx_editor, -1, 0);
                            else if ((data.BTN_RIGHT && !previous.BTN_RIGHT)) wx_editor_move(&wx_editor, 1, 0);
                            else if ((data.BTN_CROSS && !previous.BTN_CROSS)) wx_editor_type(&wx_editor);
                            else if ((data.BTN_SQUARE && !previous.BTN_SQUARE)) wx_editor_backspace(&wx_editor);
                            else if ((data.BTN_TRIANGLE && !previous.BTN_TRIANGLE)) { if (wx_editor_save(&wx_editor) && wx_editor.rename_mode) wx_fm_refresh(&wx_file_manager); }
                            else if ((data.BTN_CIRCLE && !previous.BTN_CIRCLE)) wx_desktop_handle_key(&state, WX_KEY_CANCEL);
                        } else if (state.screen == WX_SCREEN_BROWSER) {
                            if ((data.BTN_UP && !previous.BTN_UP)) wx_browser_move(&wx_browser, -1);
                            else if ((data.BTN_DOWN && !previous.BTN_DOWN)) wx_browser_move(&wx_browser, 1);
                            else if ((data.BTN_CROSS && !previous.BTN_CROSS)) wx_browser_type(&wx_browser);
                            else if ((data.BTN_SQUARE && !previous.BTN_SQUARE)) wx_browser_backspace(&wx_browser);
                            else if ((data.BTN_TRIANGLE && !previous.BTN_TRIANGLE)) wx_browser_go(&wx_browser);
                            else if ((data.BTN_CIRCLE && !previous.BTN_CIRCLE)) wx_desktop_handle_key(&state, WX_KEY_CANCEL);
                            else if ((data.BTN_START && !previous.BTN_START)) wx_desktop_handle_key(&state, WX_KEY_START);
                        } else if (state.screen == WX_SCREEN_WINDOWS_APPS) {
                            if ((data.BTN_UP && !previous.BTN_UP)) wx_apps_move(&wx_apps, -1);
                            else if ((data.BTN_DOWN && !previous.BTN_DOWN)) wx_apps_move(&wx_apps, 1);
                            else if ((data.BTN_CROSS && !previous.BTN_CROSS)) wx_apps_scan(&wx_apps);
                            else if ((data.BTN_CIRCLE && !previous.BTN_CIRCLE)) wx_desktop_handle_key(&state, WX_KEY_CANCEL);
                            else if ((data.BTN_START && !previous.BTN_START)) wx_desktop_handle_key(&state, WX_KEY_START);
                        } else if (state.screen == WX_SCREEN_FILE_MANAGER) {
                            if ((data.BTN_UP && !previous.BTN_UP)) wx_fm_move(&wx_file_manager, -1);f ((data.BTN_UP && !previous.BTN_UP)) wx_browser_move(&wx_browser, -1);\n                            else if ((data.BTN_DOWN && !previous.BTN_DOWN)) wx_browser_move(&wx_browser, 1);\n                            else if ((data.BTN_LEFT && !previous.BTN_LEFT)) wx_browser_backspace(&wx_browser);\n                            else if ((data.BTN_CROSS && !previous.BTN_CROSS)) wx_browser_type(&wx_browser);\n                            else if ((data.BTN_SQUARE && !previous.BTN_SQUARE)) wx_browser_backspace(&wx_browser);\n                            else if ((data.BTN_TRIANGLE && !previous.BTN_TRIANGLE)) wx_browser_go(&wx_browser);\n                            else if ((data.BTN_CIRCLE && !previous.BTN_CIRCLE)) wx_desktop_handle_key(&state, WX_KEY_CANCEL);\n                            else if ((data.BTN_START && !previous.BTN_START)) wx_desktop_handle_key(&state, WX_KEY_START);\n                        } else if (state.screen == WX_SCREEN_WINDOWS_APPS) {
                            if ((data.BTN_UP && !previous.BTN_UP)) wx_apps_move(&wx_apps, -1);
                            else if ((data.BTN_DOWN && !previous.BTN_DOWN)) wx_apps_move(&wx_apps, 1);
                            else if ((data.BTN_CROSS && !previous.BTN_CROSS)) wx_apps_scan(&wx_apps);
                            else if ((data.BTN_CIRCLE && !previous.BTN_CIRCLE)) wx_desktop_handle_key(&state, WX_KEY_CANCEL);
                            else if ((data.BTN_START && !previous.BTN_START)) wx_desktop_handle_key(&state, WX_KEY_START);
                        } else if (state.screen == WX_SCREEN_FILE_MANAGER) {
                            if ((data.BTN_UP && !previous.BTN_UP)) wx_fm_move(&wx_file_manager, -1);
                            else if ((data.BTN_DOWN && !previous.BTN_DOWN)) wx_fm_move(&wx_file_manager, 1);
                            else if ((data.BTN_CROSS && !previous.BTN_CROSS)) {
                                char selected_path[512];
                                if (wx_file_manager.count && wx_file_manager.selected < wx_file_manager.count && wx_file_manager.entries[wx_file_manager.selected].is_dir) wx_fm_enter(&wx_file_manager);
                                else if (wx_fm_selected_file_path(&wx_file_manager, selected_path, sizeof(selected_path)) && wx_editor_open(&wx_editor, selected_path)) state.screen = WX_SCREEN_TEXT_EDITOR;
                            }
                            else if ((data.BTN_CIRCLE && !previous.BTN_CIRCLE)) wx_fm_parent(&wx_file_manager);
                            else if ((data.BTN_TRIANGLE && !previous.BTN_TRIANGLE)) wx_fm_copy_selected(&wx_file_manager);
                            else if ((data.BTN_SQUARE && !previous.BTN_SQUARE)) wx_fm_move_selected(&wx_file_manager);
                            else if ((data.BTN_L1 && !previous.BTN_L1)) { if (wx_file_manager.trash_armed) wx_fm_trash_confirm(&wx_file_manager); else wx_fm_trash_selected(&wx_file_manager); }
                            else if ((data.BTN_R1 && !previous.BTN_R1)) wx_fm_restore_selected(&wx_file_manager);
                            else if ((data.BTN_R2 && !previous.BTN_R2)) wx_fm_create_folder(&wx_file_manager);
                            else if ((data.BTN_L2 && !previous.BTN_L2)) {
                                char rename_path[512];
                                if (!wx_file_manager.device_mode && wx_file_manager.count && wx_file_manager.selected < wx_file_manager.count &&
                                    snprintf(rename_path, sizeof(rename_path), "%s/%s", wx_file_manager.path, wx_file_manager.entries[wx_file_manager.selected].name) < (int)sizeof(rename_path) &&
                                    wx_editor_begin_rename(&wx_editor, rename_path, wx_file_manager.entries[wx_file_manager.selected].name)) state.screen = WX_SCREEN_TEXT_EDITOR;
                                else strcpy(wx_file_manager.message, "SELECT ITEM IN A FOLDER TO RENAME");
                            }
                            else if ((data.BTN_START && !previous.BTN_START)) wx_desktop_handle_key(&state, WX_KEY_START);
                        } else if (state.screen == WX_SCREEN_MEDIA_CENTER) {
                            if ((data.BTN_UP && !previous.BTN_UP)) wx_media_move(&wx_media, -1);
                            else if ((data.BTN_DOWN && !previous.BTN_DOWN)) wx_media_move(&wx_media, 1);
                            else if ((data.BTN_CROSS && !previous.BTN_CROSS)) wx_media_activate(&wx_media);
                            else if ((data.BTN_CIRCLE && !previous.BTN_CIRCLE)) wx_media_parent(&wx_media);
                            else if ((data.BTN_START && !previous.BTN_START)) wx_desktop_handle_key(&state, WX_KEY_START);
                        } else if (state.screen == WX_SCREEN_SETTINGS) {
                            if ((data.BTN_LEFT && !previous.BTN_LEFT)) wx_settings_adjust(&wx_settings, -1);
                            else if ((data.BTN_RIGHT && !previous.BTN_RIGHT)) wx_settings_adjust(&wx_settings, 1);
                            else if ((data.BTN_CIRCLE && !previous.BTN_CIRCLE)) wx_desktop_handle_key(&state, WX_KEY_CANCEL);
                            else if ((data.BTN_START && !previous.BTN_START)) wx_desktop_handle_key(&state, WX_KEY_START);
                        } else if ((data.BTN_UP && !previous.BTN_UP)) wx_desktop_handle_key(&state, WX_KEY_UP);
                        else if ((data.BTN_DOWN && !previous.BTN_DOWN)) wx_desktop_handle_key(&state, WX_KEY_DOWN);
                        else if ((data.BTN_LEFT && !previous.BTN_LEFT)) wx_desktop_handle_key(&state, WX_KEY_LEFT);
                        else if ((data.BTN_RIGHT && !previous.BTN_RIGHT)) wx_desktop_handle_key(&state, WX_KEY_RIGHT);
                        else if ((data.BTN_START && !previous.BTN_START)) wx_desktop_handle_key(&state, WX_KEY_START);
                        else if ((data.BTN_CIRCLE && !previous.BTN_CIRCLE)) wx_desktop_handle_key(&state, WX_KEY_CANCEL);
                        else if ((data.BTN_CROSS && !previous.BTN_CROSS)) wx_desktop_handle_key(&state, WX_KEY_CONFIRM);
                        previous = data;
                    }
                    break;
                }
            }
        }
        wx_render(&state);
        usleep(16000);
    }
    sysUtilUnregisterCallback(SYSUTIL_EVENT_SLOT0);
    ioPadEnd();
    wx_video_shutdown();
    free(host);
    return 0;
}