#ifndef WINDOWSX_SETTINGS_H
#define WINDOWSX_SETTINGS_H
#include <ppu-types.h>
typedef struct { unsigned int selected; unsigned int brightness; } WxSettings;
void wx_settings_init(WxSettings *settings);
void wx_settings_move(WxSettings *settings,int direction);
void wx_settings_adjust(WxSettings *settings,int direction);
void wx_settings_apply(const WxSettings *settings,u32 *pixels,u32 width,u32 height);
#endif
