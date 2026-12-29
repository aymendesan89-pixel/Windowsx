#include "text_editor.h"
#include <stdio.h>
#include <string.h>
#include <remove.h>
static const char keys[]="ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789 .,!?-";
#define WX_KEY_COLUMNS 8
void wx_editor_init(WxTextEditor*e){if(!e)return;memset(e,0,sizeof(*e));strcpy(e->status,"CROSS TYPE  SQUARE DELETE  TRIANGLE SAVE");strcpy(e->filename,"/dev_hdd0/WINDOWSX_NOTE.TXT");}
void wx_editor_move(WxTextEditor*e,int dx,int dy){int x,y,n;if(!e)return;n=(int)(sizeof(keys)-1);x=(int)(e->key_selection%WX_KEY_COLUMNS);y=(int)(e->key_selection/WX_KEY_COLUMNS);x=(x+dx+WX_KEY_COLUMNS)%WX_KEY_COLUMNS;y+=dy;if(y<0)y=0;if(y>(n-1)/WX_KEY_COLUMNS)y=(n-1)/WX_KEY_COLUMNS;e->key_selection=(unsigned int)(y*WX_KEY_COLUMNS+x);if(e->key_selection>=(unsigned int)n)e->key_selection=(unsigned int)n-1;}
void wx_editor_type(WxTextEditor*e){if(!e||e->length>=WX_EDITOR_CAPACITY-1)return;e->buffer[e->length++]=keys[e->key_selection];e->buffer[e->length]=0;}
void wx_editor_backspace(WxTextEditor*e){if(!e||!e->length)return;e->buffer[--e->length]=0;}
int wx_editor_open(WxTextEditor*e,const char*path){FILE*f;size_t n;if(!e||!path)return 0;f=fopen(path,"rb");if(!f){strcpy(e->status,"CANNOT OPEN FILE");return 0;}n=fread(e->buffer,1,WX_EDITOR_CAPACITY,f);if(n>=WX_EDITOR_CAPACITY){fclose(f);strcpy(e->status,"FILE TOO LARGE - MAX 2047 BYTES");return 0;}if(ferror(f)){fclose(f);strcpy(e->status,"READ FAILED");return 0;}fclose(f);e->length=(unsigned int)n;e->buffer[n]=0;strncpy(e->filename,path,sizeof(e->filename)-1);e->filename[sizeof(e->filename)-1]=0;strcpy(e->status,"FILE OPENED - TRIANGLE SAVE");return 1;}
int wx_editor_save(WxTextEditor*e){FILE*f;char temp[272];int n;size_t written;if(!e)return 0;n=snprintf(temp,sizeof(temp),"%s.wx_tmp",e->filename);if(n<0||(unsigned int)n>=sizeof(temp)){strcpy(e->status,"SAVE FAILED - PATH TOO LONG");return 0;}f=fopen(temp,"wb");if(!f){strcpy(e->status,"SAVE FAILED - CHECK HDD");return 0;}written=e->length?fwrite(e->buffer,1,e->length,f):0;if(written!=e->length||fflush(f)!=0){fclose(f);remove(temp);strcpy(e->status,"SAVE FAILED - WRITE ERROR");return 0;}if(fclose(f)!=0){remove(temp);strcpy(e->status,"SAVE FAILED - CLOSE ERROR");return 0;}if(rename(temp,e->filename)!=0){remove(temp);strcpy(e->status,"SAVE FAILED - REPLACE ERROR");return 0;}strcpy(e->status,"FILE SAVED SAFELY");return 1;}
