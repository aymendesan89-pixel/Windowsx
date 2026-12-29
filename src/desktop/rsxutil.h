#ifndef WINDOWSX_RSXUTIL_H
#define WINDOWSX_RSXUTIL_H
#include <ppu-types.h>
#include <rsx/rsx.h>
extern gcmContextData *wx_context;
extern u32 wx_width, wx_height, wx_current_fb;
void wx_video_init(void *host_addr, u32 host_size);
void wx_video_flip(void);
void wx_video_shutdown(void);
u32 *wx_video_framebuffer(void);
#endif
