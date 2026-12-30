#ifndef WINDOWSX_MEDIA_CENTER_H
#define WINDOWSX_MEDIA_CENTER_H
#define WX_MEDIA_MAX_ENTRIES 48
#define WX_MEDIA_NAME 96
typedef struct {
    char name[WX_MEDIA_NAME];
    int is_dir;
    int kind; /* 1 = video, 2 = audio */
} WxMediaEntry;
typedef struct {
    char path[256];
    WxMediaEntry entries[WX_MEDIA_MAX_ENTRIES];
    unsigned int count, selected;
    int device_mode;
    char message[80];
} WxMediaCenter;
void wx_media_init(WxMediaCenter *media);
void wx_media_refresh(WxMediaCenter *media);
void wx_media_move(WxMediaCenter *media, int direction);
void wx_media_activate(WxMediaCenter *media);
void wx_media_parent(WxMediaCenter *media);
#endif
