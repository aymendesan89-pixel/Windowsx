#include "file_manager.h"
#include <dirent.h>
#include <sys/stat.h>
#include <stdio.h>
#include <string.h>
static const char *devices[]={"/dev_hdd0","/dev_usb000","/dev_usb001","/dev_usb002"};
static void add(WxFileManager*f,const char*n,int d){unsigned int i;if(f->count>=WX_FM_MAX_ENTRIES)return;i=f->count++;strncpy(f->entries[i].name,n,WX_FM_NAME-1);f->entries[i].name[WX_FM_NAME-1]=0;f->entries[i].is_dir=d;}
void wx_fm_init(WxFileManager*f){if(!f)return;memset(f,0,sizeof(*f));f->device_mode=1;strcpy(f->path,"DEVICES");wx_fm_refresh(f);}
void wx_fm_refresh(WxFileManager*f){DIR*d;struct dirent*e;struct stat st;char full[512];unsigned int i;if(!f)return;f->count=0;f->selected=0;if(f->device_mode){for(i=0;i<sizeof(devices)/sizeof(devices[0]);i++){d=opendir(devices[i]);if(d){closedir(d);add(f,devices[i],1);}}strcpy(f->message,f->count?"SELECT A STORAGE DEVICE":"NO MOUNTED STORAGE FOUND");return;}d=opendir(f->path);if(!d){strcpy(f->message,"CANNOT OPEN THIS FOLDER");return;}strcpy(f->message,"X OPEN   CIRCLE BACK");while((e=readdir(d))!=0){if(!strcmp(e->d_name,".")||!strcmp(e->d_name,".."))continue;if(snprintf(full,sizeof(full),"%s/%s",f->path,e->d_name)>=(int)sizeof(full))continue;if(stat(full,&st)==0)add(f,e->d_name,S_ISDIR(st.st_mode));}closedir(d);}
void wx_fm_move(WxFileManager*f,int dir){if(!f||!f->count)return;if(dir<0)f->selected=(f->selected+f->count-1)%f->count;else f->selected=(f->selected+1)%f->count;}
void wx_fm_enter(WxFileManager*f){char next[256];DIR*d;if(!f||f->selected>=f->count)return;if(f->device_mode){strncpy(next,f->entries[f->selected].name,sizeof(next)-1);next[sizeof(next)-1]=0;d=opendir(next);if(!d){strcpy(f->message,"DEVICE NOT READY");return;}closedir(d);strncpy(f->path,next,sizeof(f->path)-1);f->path[sizeof(f->path)-1]=0;f->device_mode=0;wx_fm_refresh(f);return;}if(!f->entries[f->selected].is_dir){strcpy(f->message,"FILE PREVIEW NOT AVAILABLE YET");return;}if(snprintf(next,sizeof(next),"%s/%s",f->path,f->entries[f->selected].name)>=(int)sizeof(next))return;d=opendir(next);if(!d){strcpy(f->message,"CANNOT OPEN FOLDER");return;}closedir(d);strncpy(f->path,next,sizeof(f->path)-1);f->path[sizeof(f->path)-1]=0;wx_fm_refresh(f);}
void wx_fm_parent(WxFileManager*f){char*s;if(!f||f->device_mode)return;s=strrchr(f->path,'/');if(!s||s==f->path){f->device_mode=1;strcpy(f->path,"DEVICES");}else *s=0;wx_fm_refresh(f);}

int wx_fm_selected_file_path(WxFileManager*f,char*out,unsigned int size){
 int n;const char*name;const char*dot;
 if(!f||!out||!size||f->device_mode||f->selected>=f->count||f->entries[f->selected].is_dir)return 0;
 name=f->entries[f->selected].name;dot=strrchr(name,'.');
 if(!dot|| (strcmp(dot,".txt")&&strcmp(dot,".TXT")&&strcmp(dot,".log")&&strcmp(dot,".LOG")&&strcmp(dot,".ini")&&strcmp(dot,".INI")&&strcmp(dot,".cfg")&&strcmp(dot,".CFG")&&strcmp(dot,".md")&&strcmp(dot,".MD"))){strcpy(f->message,"TEXT FILES ONLY: TXT LOG INI CFG MD");return 0;}
 n=snprintf(out,size,"%s/%s",f->path,name);
 return n>=0&&(unsigned int)n<size;
}
