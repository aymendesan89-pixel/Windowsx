#ifndef WINDOWSX_FILE_MANAGER_H
#define WINDOWSX_FILE_MANAGER_H
#define WX_FM_MAX_ENTRIES 48
#define WX_FM_NAME 96
typedef struct { char name[WX_FM_NAME]; int is_dir; } WxFmEntry;
typedef struct {
 char path[256]; WxFmEntry entries[WX_FM_MAX_ENTRIES];
 unsigned int count, selected; int device_mode, move_armed, trash_armed; char message[80];
} WxFileManager;
void wx_fm_init(WxFileManager *fm);
void wx_fm_refresh(WxFileManager *fm);
void wx_fm_move(WxFileManager *fm,int direction);
void wx_fm_enter(WxFileManager *fm);
void wx_fm_parent(WxFileManager *fm);
int wx_fm_selected_file_path(WxFileManager *fm,char *out,unsigned int size);
int wx_fm_copy_selected(WxFileManager *fm);
int wx_fm_move_selected(WxFileManager *fm);
int wx_fm_trash_selected(WxFileManager *fm);
int wx_fm_trash_confirm(WxFileManager *fm);
int wx_fm_restore_selected(WxFileManager *fm);
int wx_fm_create_folder(WxFileManager *fm);
#endif
