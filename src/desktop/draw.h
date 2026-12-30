#ifndef WINDOWSX_DRAW_H
#define WINDOWSX_DRAW_H
#include <ppu-types.h>
#include "file_manager.h"
#include "text_editor.h"
#include "media_center.h"
#include "settings.h"
#include "windows_apps.h"
#include "windows_browser.h"
#include "screen_mirror.h"
void wx_draw_desktop(u32 *pixels, u32 width, u32 height, unsigned int selection, int start_open);
void wx_draw_app(u32 *pixels, u32 width, u32 height, const char *title);
void wx_draw_file_manager(u32 *pixels,u32 width,u32 height,const WxFileManager *fm);
void wx_draw_text_editor(u32 *pixels,u32 width,u32 height,const WxTextEditor *ed);
void wx_draw_media_center(u32 *pixels,u32 width,u32 height,const WxMediaCenter *media);
void wx_draw_windows_apps(u32 *pixels,u32 width,u32 height,const WxWindowsApps *apps);
void wx_draw_browser(u32 *pixels,u32 width,u32 height,const WxWindowsBrowser *browser);
void wx_draw_screen_mirror(u32 *pixels,u32 width,u32 height,const WxScreenMirror *mirror);
#endif