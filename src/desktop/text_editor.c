#include "text_editor.h"
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>
#include <errno.h>
static const char keys[]="ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789 .,!?-";
#define WX_KEY_COLUMNS 8
void wx_editor_init(WxTextEditor*e){if(!e)return;memset(e,0,sizeof(*e));strcpy(e->status,"CROSS TYPE  SQUARE DELETE  TRIANGLE SAVE");strcpy(e->filename,"/dev_hdd0/WINDOWSX_NOTE.TXT");}
void wx_editor_move(WxTextEditor*e,int dx,int dy){int x,y,n;if(!e)return;n=(int)(sizeof(keys)-1);x=(int)(e->key_selection%WX_KEY_COLUMNS);y=(int)(e->key_selection/WX_KEY_COLUMNS);x=(x+dx+WX_KEY_COLUMNS)%WX_KEY_COLUMNS;y+=dy;if(y<0)y=0;if(y>(n-1)/WX_KEY_COLUMNS)y=(n-1)/WX_KEY_COLUMNS;e->key_selection=(unsigned int)(y*WX_KEY_COLUMNS+x);if(e->key_selection>=(unsigned int)n)e->key_selection=(unsigned int)n-1;}
void wx_editor_type(WxTextEditor*e){if(!e||e->length>=WX_EDITOR_CAPACITY-1)return;e->buffer[e->length++]=keys[e->key_selection];e->buffer[e->length]=0;}
void wx_editor_backspace(WxTextEditor*e){if(!e||!e->length)return;e->buffer[--e->length]=0;}
int wx_editor_open(WxTextEditor*e,const char*path){FILE*f;size_t n;if(!e||!path)return 0;f=fopen(path,"rb");if(!f){strcpy(e->status,"CANNOT OPEN FILE");return 0;}n=fread(e->buffer,1,WX_EDITOR_CAPACITY,f);if(n>=WX_EDITOR_CAPACITY){fclose(f);strcpy(e->status,"FILE TOO LARGE - MAX 2047 BYTES");return 0;}if(ferror(f)){fclose(f);strcpy(e->status,"READ FAILED");return 0;}fclose(f);e->length=(unsigned int)n;e->buffer[n]=0;strncpy(e->filename,path,sizeof(e->filename)-1);e->filename[sizeof(e->filename)-1]=0;strcpy(e->status,"FILE OPENED - TRIANGLE SAVE");return 1;}
int wx_editor_begin_rename(WxTextEditor*e,const char*path,const char*name){
 size_t n;if(!e||!path||!name)return 0;n=strlen(name);
 if(!n||n>=WX_EDITOR_CAPACITY||!strcmp(name,".")||!strcmp(name,"..")||strchr(name,'/')||strchr(name,'\\\\')){if(e)strcpy(e->status,"INVALID NAME");return 0;}
 if(strlen(path)>=sizeof(e->filename)){strcpy(e->status,"SOURCE PATH TOO LONG");return 0;}
 strncpy(e->buffer,name,WX_EDITOR_CAPACITY-1);e->buffer[n]=0;e->length=(unsigned int)n;e->key_selection=0;
 strcpy(e->filename,path);e->rename_mode=1;strcpy(e->status,"EDIT NAME - TRIANGLE CONFIRM");return 1;
}
int wx_editor_save(WxTextEditor*e){FILE*f;char temp[272];int n;size_t written;if(!e)return 0;
 if(e->rename_mode){char target[512],parent[256];char *slash;struct stat st;size_t len;
  if(!e->length||e->length>=WX_EDITOR_CAPACITY){strcpy(e->status,"INVALID NAME");return 0;}
  if(strchr(e->buffer,'/')||strchr(e->buffer,'\\\\')||!strcmp(e->buffer,".")||!strcmp(e->buffer,"..")){strcpy(e->status,"INVALID NAME");return 0;}
  strncpy(parent,e->filename,sizeof(parent)-1);parent[sizeof(parent)-1]=0;slash=strrchr(parent,'/');if(!slash){strcpy(e->status,"INVALID SOURCE PATH");return 0;}*slash=0;
  n=snprintf(target,sizeof(target),"%s/%s",parent,e->buffer);if(n<0||(unsigned int)n>=sizeof(target)){strcpy(e->status,"NEW PATH TOO LONG");return 0;}
  if(!strcmp(target,e->filename)){strcpy(e->status,"NAME UNCHANGED");return 1;}
  if(stat(target,&st)==0){strcpy(e->status,"NAME EXISTS - NOT OVERWRITTEN");return 0;}
  if(errno!=ENOENT){strcpy(e->status,"CANNOT CHECK NEW NAME");return 0;}
  if(rename(e->filename,target)!=0){strcpy(e->status,"RENAME FAILED");return 0;}
  strncpy(e->filename,target,sizeof(e->filename)-1);e->filename[sizeof(e->filename)-1]=0;strcpy(e->status,"ITEM RENAMED");return 1;
 }
 n=snprintf(temp,sizeof(temp),"%s.wx_tmp",e->filename);if(n<0||(unsigned int)n>=sizeof(temp)){strcpy(e->status,"SAVE FAILED - PATH TOO LONG");return 0;}f=fopen(temp,"wb");if(!f){strcpy(e->status,"SAVE FAILED - CHECK HDD");return 0;}written=e->length?fwrite(e->buffer,1,e->length,f):0;if(written!=e->length||fflush(f)!=0){fclose(f);remove(temp);strcpy(e->status,"SAVE FAILED - WRITE ERROR");return 0;}if(fclose(f)!=0){remove(temp);strcpy(e->status,"SAVE FAILED - CLOSE ERROR");return 0;}if(rename(temp,e->filename)!=0){remove(temp);strcpy(e->status,"SAVE FAILED - REPLACE ERROR");return 0;}strcpy(e->status,"FILE SAVED SAFELY");return 1;}
