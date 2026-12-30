#include "file_manager.h"
#include <dirent.h>
#include <sys/stat.h>
#include <stdio.h>
#include <string.h>
#include <errno.h>
static const char *devices[]={"/dev_hdd0","/dev_usb000","/dev_usb001","/dev_usb002"};
static void add(WxFileManager*f,const char*n,int d){unsigned int i;if(f->count>=WX_FM_MAX_ENTRIES)return;i=f->count++;strncpy(f->entries[i].name,n,WX_FM_NAME-1);f->entries[i].name[WX_FM_NAME-1]=0;f->entries[i].is_dir=d;}
void wx_fm_init(WxFileManager*f){if(!f)return;memset(f,0,sizeof(*f));f->device_mode=1;strcpy(f->path,"DEVICES");wx_fm_refresh(f);}
void wx_fm_refresh(WxFileManager*f){DIR*d;struct dirent*e;struct stat st;char full[512];unsigned int i;if(!f)return;f->count=0;f->selected=0;if(f->device_mode){for(i=0;i<sizeof(devices)/sizeof(devices[0]);i++){d=opendir(devices[i]);if(d){closedir(d);add(f,devices[i],1);}}strcpy(f->message,f->count?"SELECT A STORAGE DEVICE":"NO MOUNTED STORAGE FOUND");return;}d=opendir(f->path);if(!d){strcpy(f->message,"CANNOT OPEN THIS FOLDER");return;}strcpy(f->message,"X OPEN   CIRCLE BACK");while((e=readdir(d))!=0){if(!strcmp(e->d_name,".")||!strcmp(e->d_name,".."))continue;if(strlen(e->d_name)>7&&!strcmp(e->d_name+strlen(e->d_name)-7,".wxmeta"))continue;if(snprintf(full,sizeof(full),"%s/%s",f->path,e->d_name)>=(int)sizeof(full))continue;if(stat(full,&st)==0)add(f,e->d_name,S_ISDIR(st.st_mode));}closedir(d);}
void wx_fm_move(WxFileManager*f,int dir){if(!f||!f->count)return;f->move_armed=0;f->trash_armed=0;if(dir<0)f->selected=(f->selected+f->count-1)%f->count;else f->selected=(f->selected+1)%f->count;}
void wx_fm_enter(WxFileManager*f){char next[256];DIR*d;if(!f||f->selected>=f->count)return;f->move_armed=0;f->trash_armed=0;if(f->device_mode){strncpy(next,f->entries[f->selected].name,sizeof(next)-1);next[sizeof(next)-1]=0;d=opendir(next);if(!d){strcpy(f->message,"DEVICE NOT READY");return;}closedir(d);strncpy(f->path,next,sizeof(f->path)-1);f->path[sizeof(f->path)-1]=0;f->device_mode=0;wx_fm_refresh(f);return;}if(!f->entries[f->selected].is_dir){strcpy(f->message,"FILE PREVIEW NOT AVAILABLE YET");return;}if(snprintf(next,sizeof(next),"%s/%s",f->path,f->entries[f->selected].name)>=(int)sizeof(next))return;d=opendir(next);if(!d){strcpy(f->message,"CANNOT OPEN FOLDER");return;}closedir(d);strncpy(f->path,next,sizeof(f->path)-1);f->path[sizeof(f->path)-1]=0;wx_fm_refresh(f);}
void wx_fm_parent(WxFileManager*f){char*s;if(!f)return;f->move_armed=0;if(f->device_mode)return;s=strrchr(f->path,'/');if(!s||s==f->path){f->device_mode=1;strcpy(f->path,"DEVICES");}else *s=0;wx_fm_refresh(f);}
int wx_fm_selected_file_path(WxFileManager*f,char*out,unsigned int size){
 int n;const char*name;const char*dot;
 if(!f||!out||!size||f->device_mode||f->selected>=f->count||f->entries[f->selected].is_dir)return 0;
 name=f->entries[f->selected].name;dot=strrchr(name,'.');
 if(!dot||(strcmp(dot,".txt")&&strcmp(dot,".TXT")&&strcmp(dot,".log")&&strcmp(dot,".LOG")&&strcmp(dot,".ini")&&strcmp(dot,".INI")&&strcmp(dot,".cfg")&&strcmp(dot,".CFG")&&strcmp(dot,".md")&&strcmp(dot,".MD"))){strcpy(f->message,"TEXT FILES ONLY: TXT LOG INI CFG MD");return 0;}
 n=snprintf(out,size,"%s/%s",f->path,name);
 return n>=0&&(unsigned int)n<size;
}
int wx_fm_copy_selected(WxFileManager*f){
 char src[512],dst[512],buffer[16384];FILE*in,*out;size_t n;struct stat st;int ok=1;
 if(!f||f->device_mode||f->selected>=f->count||f->entries[f->selected].is_dir){if(f)strcpy(f->message,"SELECT A FILE TO COPY");return 0;}
 if(snprintf(src,sizeof(src),"%s/%s",f->path,f->entries[f->selected].name)>=(int)sizeof(src)){strcpy(f->message,"SOURCE PATH TOO LONG");return 0;}
 if(stat(src,&st)!=0||!S_ISREG(st.st_mode)){strcpy(f->message,"SOURCE FILE NOT AVAILABLE");return 0;}
 if(mkdir("/dev_hdd0/WINDOWSX_BACKUP",0777)!=0){if(stat("/dev_hdd0/WINDOWSX_BACKUP",&st)!=0||!S_ISDIR(st.st_mode)){strcpy(f->message,"CANNOT CREATE BACKUP FOLDER");return 0;}}
 if(snprintf(dst,sizeof(dst),"/dev_hdd0/WINDOWSX_BACKUP/%s",f->entries[f->selected].name)>=(int)sizeof(dst)){strcpy(f->message,"DESTINATION PATH TOO LONG");return 0;}
 if(stat(dst,&st)==0){strcpy(f->message,"BACKUP EXISTS - NOT OVERWRITTEN");return 0;}
 in=fopen(src,"rb");if(!in){strcpy(f->message,"CANNOT READ SOURCE FILE");return 0;}
 out=fopen(dst,"wb");if(!out){fclose(in);strcpy(f->message,"CANNOT CREATE BACKUP FILE");return 0;}
 while((n=fread(buffer,1,sizeof(buffer),in))>0){if(fwrite(buffer,1,n,out)!=n){ok=0;break;}}
 if(ferror(in))ok=0;
 if(fclose(in)!=0)ok=0;
 if(fclose(out)!=0)ok=0;
 if(!ok){remove(dst);strcpy(f->message,"COPY FAILED - PARTIAL FILE REMOVED");return 0;}
 strcpy(f->message,"COPIED TO HDD0/WINDOWSX_BACKUP");
 return 1;
}


static int wx_copy_path(const char *src,const char *dst){
 FILE *in,*out;char buffer[16384];size_t n;int ok=1;struct stat st;
 if(stat(dst,&st)==0)return 0;
 in=fopen(src,"rb");if(!in)return 0;
 out=fopen(dst,"wb");if(!out){fclose(in);return 0;}
 while((n=fread(buffer,1,sizeof(buffer),in))>0)if(fwrite(buffer,1,n,out)!=n){ok=0;break;}
 if(ferror(in))ok=0;
 if(fclose(in)!=0)ok=0;
 if(fclose(out)!=0)ok=0;
 if(!ok){remove(dst);return 0;}return 1;
}
int wx_fm_trash_selected(WxFileManager*f){
 char src[512],dst[512],meta[512];FILE*m;struct stat st;
 if(!f||f->device_mode||f->selected>=f->count||f->entries[f->selected].is_dir){if(f)strcpy(f->message,"SELECT A FILE FOR RECYCLE BIN");return 0;}
 if(f->trash_armed){f->trash_armed=0;strcpy(f->message,"RECYCLE CONFIRMATION CANCELLED");return 0;}
 f->trash_armed=1;strcpy(f->message,"PRESS L1 AGAIN TO SEND FILE TO RECYCLE BIN");return 0;
}
int wx_fm_trash_confirm(WxFileManager*f){
 char src[512],dst[512],meta[512];FILE*m;struct stat st;
 if(!f||f->device_mode||f->selected>=f->count||f->entries[f->selected].is_dir){if(f)strcpy(f->message,"SELECT A FILE FOR RECYCLE BIN");return 0;}
 f->trash_armed=0;
 if(snprintf(src,sizeof(src),"%s/%s",f->path,f->entries[f->selected].name)>=(int)sizeof(src)){strcpy(f->message,"SOURCE PATH TOO LONG");return 0;}
 if(stat(src,&st)!=0||!S_ISREG(st.st_mode)){strcpy(f->message,"SOURCE FILE NOT AVAILABLE");return 0;}
 if(mkdir("/dev_hdd0/WINDOWSX_RECYCLE",0777)!=0&&(stat("/dev_hdd0/WINDOWSX_RECYCLE",&st)!=0||!S_ISDIR(st.st_mode))){strcpy(f->message,"CANNOT CREATE RECYCLE BIN");return 0;}
 if(snprintf(dst,sizeof(dst),"/dev_hdd0/WINDOWSX_RECYCLE/%s",f->entries[f->selected].name)>=(int)sizeof(dst)||snprintf(meta,sizeof(meta),"%s.wxmeta",dst)>=(int)sizeof(meta)){strcpy(f->message,"RECYCLE PATH TOO LONG");return 0;}
 if(stat(dst,&st)==0||stat(meta,&st)==0){strcpy(f->message,"RECYCLE NAME EXISTS - NOT OVERWRITTEN");return 0;}
 if(!wx_copy_path(src,dst)){strcpy(f->message,"RECYCLE COPY FAILED - SOURCE KEPT");return 0;}
 m=fopen(meta,"wb");if(!m){remove(dst);strcpy(f->message,"RECYCLE INFO FAILED - SOURCE KEPT");return 0;}
 {int meta_ok=(fputs(src,m)>=0);if(fclose(m)!=0)meta_ok=0;if(!meta_ok){remove(dst);remove(meta);strcpy(f->message,"RECYCLE INFO FAILED - SOURCE KEPT");return 0;}}
 if(remove(src)!=0){remove(dst);remove(meta);strcpy(f->message,"SOURCE NOT REMOVED - ORIGINAL KEPT");return 0;}
 wx_fm_refresh(f);strcpy(f->message,"FILE MOVED TO RECYCLE BIN");return 1;
}
int wx_fm_restore_selected(WxFileManager*f){
 char src[512],meta[512],dst[512];FILE*m;struct stat st;size_t n;
 if(!f||f->device_mode||strcmp(f->path,"/dev_hdd0/WINDOWSX_RECYCLE")||f->selected>=f->count||f->entries[f->selected].is_dir){if(f)strcpy(f->message,"OPEN RECYCLE BIN AND SELECT A FILE");return 0;}
 if(snprintf(src,sizeof(src),"%s/%s",f->path,f->entries[f->selected].name)>=(int)sizeof(src)||snprintf(meta,sizeof(meta),"%s.wxmeta",src)>=(int)sizeof(meta)){strcpy(f->message,"RECYCLE PATH TOO LONG");return 0;}
 m=fopen(meta,"rb");if(!m){strcpy(f->message,"ORIGINAL LOCATION INFO MISSING");return 0;}
 n=fread(dst,1,sizeof(dst)-1,m);{int read_ok=!ferror(m);if(fclose(m)!=0)read_ok=0;if(!read_ok||n==0||n>=sizeof(dst)-1){strcpy(f->message,"CANNOT READ ORIGINAL LOCATION");return 0;}}dst[n]=0;
 if(dst[n-1]=='\n')dst[n-1]=0;
 if(!dst[0]||strstr(dst,"/WINDOWSX_RECYCLE/")){strcpy(f->message,"INVALID ORIGINAL LOCATION");return 0;}
 if(stat(dst,&st)==0){strcpy(f->message,"RESTORE TARGET EXISTS - NOT OVERWRITTEN");return 0;}
 if(!wx_copy_path(src,dst)){strcpy(f->message,"RESTORE FAILED - RECYCLED FILE KEPT");return 0;}
 if(remove(src)!=0){remove(dst);strcpy(f->message,"RESTORE FAILED - RECYCLED FILE KEPT");return 0;}
 remove(meta);wx_fm_refresh(f);strcpy(f->message,"FILE RESTORED TO ORIGINAL FOLDER");return 1;
}

int wx_fm_move_selected(WxFileManager*f){
 char src[512];
 struct stat st;
 if(!f||f->device_mode||f->selected>=f->count||f->entries[f->selected].is_dir){
  if(f)strcpy(f->message,"SELECT A FILE TO MOVE");
  return 0;
 }
 if(!f->move_armed){
  f->move_armed=1;
  strcpy(f->message,"PRESS SQUARE AGAIN TO MOVE TO HDD BACKUP");
  return 0;
 }
 f->move_armed=0;
 if(snprintf(src,sizeof(src),"%s/%s",f->path,f->entries[f->selected].name)>=(int)sizeof(src)){
  strcpy(f->message,"SOURCE PATH TOO LONG");return 0;
 }
 if(stat(src,&st)!=0||!S_ISREG(st.st_mode)){
  strcpy(f->message,"SOURCE FILE NOT AVAILABLE");return 0;
 }
 if(!wx_fm_copy_selected(f))return 0;
 if(remove(src)!=0){
  strcpy(f->message,"COPIED - SOURCE NOT REMOVED");return 0;
 }
 wx_fm_refresh(f);
 strcpy(f->message,"MOVED TO HDD0/WINDOWSX_BACKUP");
 return 1;
}

int wx_fm_create_folder(WxFileManager *f){
 char path[512],name[64];struct stat st;int i;
 if(!f||f->device_mode){if(f)strcpy(f->message,"OPEN A STORAGE FOLDER FIRST");return 0;}
 f->move_armed=0;f->trash_armed=0;
 for(i=0;i<100;i++){
  if(i==0)snprintf(name,sizeof(name),"NEW_FOLDER");
  else snprintf(name,sizeof(name),"NEW_FOLDER_%d",i);
  if(snprintf(path,sizeof(path),"%s/%s",f->path,name)>=(int)sizeof(path)){
   strcpy(f->message,"FOLDER PATH TOO LONG");return 0;
  }
  if(stat(path,&st)==0)continue;
  if(errno!=ENOENT){strcpy(f->message,"CANNOT CHECK FOLDER NAME");return 0;}
  if(mkdir(path,0777)==0){wx_fm_refresh(f);strcpy(f->message,"NEW FOLDER CREATED");return 1;}
  strcpy(f->message,"FOLDER CREATION FAILED");return 0;
 }
 strcpy(f->message,"TOO MANY NEW_FOLDER NAMES");return 0;
}
