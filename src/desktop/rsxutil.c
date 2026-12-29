#include <string.h>
#include <unistd.h>
#include <malloc.h>
#include <ppu-types.h>
#include <rsx/rsx.h>
#include <sysutil/video.h>
#include "rsxutil.h"

#define WX_CB_SIZE (0x100000)
gcmContextData *wx_context = 0;
u32 wx_width, wx_height, wx_current_fb = 0;
static u32 wx_first_fb = 1, wx_pitch, wx_offsets[2];
static void wx_set_target(u32 index);
static u32 *wx_color[2], *wx_depth;
static u32 wx_depth_offset;

static void wx_wait_flip(void) {
    while (gcmGetFlipStatus() != 0) usleep(200);
    gcmResetFlipStatus();
}
void wx_video_init(void *host_addr, u32 host_size) {
    videoState state;
    videoResolution res;
    videoConfiguration cfg;
    rsxInit(&wx_context, WX_CB_SIZE, host_size, host_addr);
    videoGetState(0, 0, &state);
    videoGetResolution(state.displayMode.resolution, &res);
    memset(&cfg, 0, sizeof(cfg));
    cfg.resolution = state.displayMode.resolution;
    cfg.format = VIDEO_BUFFER_FORMAT_XRGB;
    cfg.pitch = res.width * sizeof(u32);
    videoConfigure(0, &cfg, 0, 0);
    gcmSetFlipMode(GCM_FLIP_VSYNC);
    wx_width = res.width; wx_height = res.height;
    wx_pitch = wx_width * sizeof(u32);
    wx_color[0] = (u32*)rsxMemalign(64, wx_height * wx_pitch);
    wx_color[1] = (u32*)rsxMemalign(64, wx_height * wx_pitch);
    rsxAddressToOffset(wx_color[0], &wx_offsets[0]);
    rsxAddressToOffset(wx_color[1], &wx_offsets[1]);
    gcmSetDisplayBuffer(0, wx_offsets[0], wx_pitch, wx_width, wx_height);
    gcmSetDisplayBuffer(1, wx_offsets[1], wx_pitch, wx_width, wx_height);
    wx_depth = (u32*)rsxMemalign(64, wx_height * wx_pitch * 2);
    rsxAddressToOffset(wx_depth, &wx_depth_offset);
    wx_set_target(wx_current_fb);
}
static void wx_set_target(u32 index) {
    gcmSurface sf;
    memset(&sf, 0, sizeof(sf));
    sf.colorFormat = GCM_SURFACE_X8R8G8B8;
    sf.colorTarget = GCM_SURFACE_TARGET_0;
    sf.colorLocation[0] = GCM_LOCATION_RSX;
    sf.colorOffset[0] = wx_offsets[index];
    sf.colorPitch[0] = wx_pitch;
    sf.depthFormat = GCM_SURFACE_ZETA_Z16;
    sf.depthLocation = GCM_LOCATION_RSX;
    sf.depthOffset = wx_depth_offset;
    sf.depthPitch = wx_pitch;
    sf.type = GCM_SURFACE_TYPE_LINEAR;
    sf.antiAlias = GCM_SURFACE_CENTER_1;
    sf.width = wx_width; sf.height = wx_height;
    rsxSetSurface(wx_context, &sf);
}
u32 *wx_video_framebuffer(void) { return wx_color[wx_current_fb]; }\n\nvoid wx_video_flip(void) {
    if (!wx_first_fb) wx_wait_flip(); else gcmResetFlipStatus();
    gcmSetFlip(wx_context, wx_current_fb);
    rsxFlushBuffer(wx_context);
    gcmSetWaitFlip(wx_context);
    wx_current_fb ^= 1;
    wx_set_target(wx_current_fb);
    wx_first_fb = 0;
}
void wx_video_shutdown(void) {
    if (wx_context) { rsxFinish(wx_context, 1); wx_context = 0; }
}
