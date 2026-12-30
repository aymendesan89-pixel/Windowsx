#ifndef WINDOWSX_WINDOWS_APPS_H
#define WINDOWSX_WINDOWS_APPS_H
#define WX_APPS_MAX 32
#define WX_APPS_NAME 96
typedef struct {
    char name[WX_APPS_NAME];
    unsigned short machine;
    int valid_pe;
} WxWindowsApp;
typedef struct {
    WxWindowsApp entries[WX_APPS_MAX];
    unsigned int count;
    unsigned int selected;
    char status[128];
} WxWindowsApps;
void wx_apps_init(WxWindowsApps *apps);
void wx_apps_scan(WxWindowsApps *apps);
void wx_apps_move(WxWindowsApps *apps, int delta);
#endif