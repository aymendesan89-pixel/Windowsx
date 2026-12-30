#ifndef WINDOWSX_TEXT_EDITOR_H
#define WINDOWSX_TEXT_EDITOR_H
#define WX_EDITOR_CAPACITY 2048
typedef struct {
 char buffer[WX_EDITOR_CAPACITY];
 unsigned int length;
 unsigned int key_selection;
 char status[48];
 char filename[256];
 int rename_mode;
} WxTextEditor;
void wx_editor_init(WxTextEditor *ed);
void wx_editor_move(WxTextEditor *ed,int dx,int dy);
void wx_editor_type(WxTextEditor *ed);
int wx_editor_open(WxTextEditor *ed,const char *path);
void wx_editor_backspace(WxTextEditor *ed);
int wx_editor_save(WxTextEditor *ed);
int wx_editor_begin_rename(WxTextEditor *ed,const char *path,const char *name);
#endif
