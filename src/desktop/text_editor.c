#include "text_editor.h"
#include <stdio.h>
#include <string.h>
static const char keys[]="ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789 .,!?-";
#define WX_KEY_COLUMNS 8
void wx_editor_init(WxTextEditor*e){if(!e)return;memset(e,0,sizeof(*e));strcpy(e->status,"CROSS TYPE  SQUARE DELETE  TRIANGLE SAVE");}
void wx_editor_move(WxTextEditor*e,int dx,int dy){int x,y,n;if(!e)return;n=(int)(sizeof(keys)-1);x=(int)(e->key_selection%WX_KEY_COLUMNS);y=(int)(e->key_selection/WX_KEY_COLUMNS);x=(x+dx+WX_KEY_COLUMNS)%WX_KEY_COLUMNS;y+=dy;if(y<0)y=0;if(y>(n-1)/WX_KEY_COLUMNS)y=(n-1)/WX_KEY_COLUMNS;e->key_selection=(unsigned int)(y*WX_KEY_COLUMNS+x);if(e->key_selection>=(unsigned int)n)e->key_selection=(unsigned int)n-1;}
void wx_editor_type(WxTextEditor*e){if(!e||e->length>=WX_EDITOR_CAPACITY-1)return;e->buffer[e->length++]=keys[e->key_selection];e->buffer[e->length]=0;}
void wx_editor_backspace(WxTextEditor*e){if(!e||!e->length)return;e->buffer[--e->length]=0;}
int wx_editor_save(WxTextEditor*e){FILE*f;if(!e)return 0;f=fopen("/dev_hdd0/WINDOWSX_NOTE.TXT","wb");if(!f){strcpy(e->status,"SAVE FAILED - CHECK HDD");return 0;}if(e->length&&fwrite(e->buffer,1,e->length,f)!=e->length){fclose(f);strcpy(e->status,"SAVE FAILED");return 0;}fclose(f);strcpy(e->status,"SAVED: /dev_hdd0/WINDOWSX_NOTE.TXT");return 1;}
