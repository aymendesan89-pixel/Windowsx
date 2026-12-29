#ifndef WINDOWSX_DRAW_H
#define WINDOWSX_DRAW_H
#include <ppu-types.h>
void wx_draw_desktop(u32 *pixels, u32 width, u32 height, unsigned int selection, int start_open);
void wx_draw_app(u32 *pixels, u32 width, u32 height, const char *title);
#endif
