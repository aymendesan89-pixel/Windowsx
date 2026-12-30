#include "draw.h"
#include <string.h>
static void pixel(u32 *p,u32 w,u32 h,int x,int y,u32 c){if(x>=0&&y>=0&&(u32)x<w&&(u32)y<h)p[(u32)y*w+(u32)x]=c;}
static void rect(u32*p,u32 w,u32 h,int x,int y,int rw,int rh,u32 c){int a,b;if(rw<0||rh<0)return;for(b=0;b<rh;b++)for(a=0;a<rw;a++)pixel(p,w,h,x+a,y+b,c);}
static const unsigned char glyphs[36][7]={
{14,17,17,31,17,17,17},{30,17,17,30,17,17,30},{14,17,16,16,16,17,14},{30,17,17,17,17,17,30},{31,16,16,30,16,16,31},{31,16,16,30,16,16,16},{14,17,16,23,17,17,15},{17,17,17,31,17,17,17},{14,4,4,4,4,4,14},{7,2,2,2,18,18,12},{17,18,20,24,20,18,17},{16,16,16,16,16,16,31},{17,27,21,21,17,17,17},{17,25,21,19,17,17,17},{14,17,17,17,17,17,14},{30,17,17,30,16,16,16},{14,17,17,17,21,18,13},{30,17,17,30,20,18,17},{15,16,16,14,1,1,30},{31,4,4,4,4,4,4},{17,17,17,17,17,17,14},{17,17,17,17,17,10,4},{17,17,17,21,21,21,10},{17,17,10,4,10,17,17},{17,17,10,4,4,4,4},{31,1,2,4,8,16,31},{14,17,19,21,25,17,14},{4,12,4,4,4,4,14},{14,17,1,2,4,8,31},{30,1,1,14,1,1,30},{2,6,10,18,31,2,2},{31,16,16,30,1,1,30},{14,16,16,30,17,17,14},{31,1,2,4,8,8,8},{14,17,17,14,17,17,14},{14,17,17,15,1,1,14}};
static void text(u32*p,u32 w,u32 h,int x,int y,const char*s,u32 color,int scale){for(;*s;s++){unsigned char ch=(unsigned char)*s;int idx=-1,r,col;if(ch>='a'&&ch<='z')ch=(unsigned char)(ch-32);if(ch>='A'&&ch<='Z')idx=ch-'A';else if(ch>='0'&&ch<='9')idx=26+ch-'0';if(idx>=0){for(r=0;r<7;r++)for(col=0;col<5;col++)if(glyphs[idx][r]&(1<<(4-col)))rect(p,w,h,x+col*scale,y+r*scale,scale,scale,color);}else if(ch=='-')rect(p,w,h,x,y+3*scale,4*scale,scale,color);x+=6*scale;}}
static void icon(u32*p,u32 w,u32 h,int x,int y,int kind,int selected){u32 bg=selected?0x665C9FEA:0x553A6B9A;rect(p,w,h,x-10,y-8,92,78,bg);if(kind==0){rect(p,w,h,x+8,y+8,48,38,0xFFE8B64D);rect(p,w,h,x+8,y+8,20,8,0xFFFFD66B);rect(p,w,h,x+13,y+20,38,3,0xFF9B6A24);}if(kind==1){rect(p,w,h,x+12,y+5,38,38,0xFF4DB6AC);rect(p,w,h,x+20,y+13,22,22,0xFF173B55);rect(p,w,h,x+28,y+20,8,8,0xFFFFFFFF);}if(kind==2){rect(p,w,h,x+12,y+4,38,42,0xFFF2F2F2);rect(p,w,h,x+19,y+14,24,3,0xFF3478B8);rect(p,w,h,x+19,y+22,24,3,0xFF3478B8);rect(p,w,h,x+19,y+30,18,3,0xFF3478B8);}if(kind==3){rect(p,w,h,x+13,y+5,36,36,0xFF9CB4C9);rect(p,w,h,x+22,y+14,18,18,0xFF41566C);}if(kind==4){rect(p,w,h,x+10,y+8,42,32,0xFF78A9D1);rect(p,w,h,x+15,y+13,32,22,0xFF263C5A);}}
void wx_draw_desktop(u32*p,u32 w,u32 h,unsigned int selection,int start_open){u32 x,y;if(!p||!w||!h)return;for(y=0;y<h;y++){u32 b=0xFF142A48+(y*18/h);for(x=0;x<w;x++){u32 r=13+(x*18/w),g=35+(y*20/h);p[y*w+x]=0xFF000000|(r<<16)|(g<<8)|b;}}rect(p,w,h,0,(int)h-54,(int)w,54,0xE9162233);text(p,w,h,22,(int)h-38,"WINDOWS X",0xFFFFFFFF,2);text(p,w,h,(int)w-170,(int)h-36,"1080P",0xFFDCE8F5,2);{const char*labels[5]={"FILES","MEDIA","EDITOR","SETTINGS","ABOUT"};int i;for(i=0;i<5;i++){int ix=34+(i%2)*120,iy=40+(i/2)*122;icon(p,w,h,ix,iy,i,i==(int)selection);text(p,w,h,ix-5,iy+56,labels[i],0xFFFFFFFF,1);}}if(start_open){int sx=24,sy=(int)h-470;rect(p,w,h,sx,sy,390,420,0xF025354A);rect(p,w,h,sx,sy,390,42,0xFF31577C);text(p,w,h,sx+18,sy+15,"WINDOWS X",0xFFFFFFFF,2);const char*items[8]={"FILE MANAGER","MEDIA CENTER","TEXT EDITOR","SETTINGS","ABOUT","WINDOWS EXE APPS","WINDOWS BROWSER","PS3 SCREEN MIRROR"};int i;for(i=0;i<8;i++){int yy=sy+48+i*44;if(i==(int)selection)rect(p,w,h,sx+10,yy-8,370,48,0xFF426C91);text(p,w,h,sx+24,yy+4,items[i],0xFFFFFFFF,2);}}}
void wx_draw_app(u32*p,u32 w,u32 h,const char*title){if(!p||!w||!h)return;rect(p,w,h,90,65,(int)w-180,(int)h-155,0xFFF0F3F7);rect(p,w,h,90,65,(int)w-180,48,0xFF244E75);text(p,w,h,116,82,title?title:"WINDOWS X",0xFFFFFFFF,2);rect(p,w,h,90,(int)h-54,(int)w-180,1,0xFFB8C4D0);text(p,w,h,125,145,"WELCOME TO WINDOWS X",0xFF20364C,3);text(p,w,h,125,190,"PRESS CIRCLE TO RETURN",0xFF38566F,2);}
void wx_draw_file_manager(u32*p,u32 w,u32 h,const WxFileManager*f){unsigned int i;int y;if(!p||!f)return;rect(p,w,h,60,45,(int)w-120,(int)h-110,0xFFF0F3F7);rect(p,w,h,60,45,(int)w-120,50,0xFF244E75);text(p,w,h,82,62,"FILE MANAGER",0xFFFFFFFF,2);text(p,w,h,85,112,f->device_mode?"STORAGE DEVICES":"FOLDER CONTENTS",0xFF20364C,2);{unsigned int start=f->selected>=10?f->selected-9:0;unsigned int end=start+10;if(end>f->count)end=f->count;for(i=start;i<end;i++){y=150+(int)(i-start)*54;if(i==f->selected)rect(p,w,h,78,y-8,(int)w-156,45,0xFFB8D3EA);rect(p,w,h,91,y,26,24,f->entries[i].is_dir?0xFFE3B44D:0xFF7D9DB8);text(p,w,h,132,y+6,f->entries[i].name,0xFF20364C,2);}}text(p,w,h,85,(int)h-90,f->message,0xFF31506B,2);text(p,w,h,85,(int)h-62,"X OPEN O BACK TRI COPY SQ MOVE L1 TRASH R1 RESTORE R2 NEW L2 RENAME",0xFF31506B,1);}
void wx_draw_text_editor(u32*p,u32 w,u32 h,const WxTextEditor*e){static const char keys[]="ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789 .,!?-";unsigned int i;int x,y,line=0,col=0;char chunk[64];if(!p||!e)return;rect(p,w,h,48,32,(int)w-96,(int)h-64,0xFFF1F4F8);rect(p,w,h,48,32,(int)w-96,48,0xFF244E75);text(p,w,h,70,49,e->rename_mode?"RENAME ITEM":"TEXT EDITOR",0xFFFFFFFF,2);rect(p,w,h,72,100,(int)w-144,235,0xFFFFFFFF);for(i=0;i<e->length&&line<7;i++){char ch=e->buffer[i];if(ch=='\n'||col>=62){chunk[col]=0;text(p,w,h,88,116+line*28,chunk,0xFF20364C,2);line++;col=0;if(ch=='\n')continue;}if(ch!='\\n')chunk[col++]=ch;}if(col&&line<8){chunk[col]=0;text(p,w,h,88,116+line*28,chunk,0xFF20364C,2);}for(i=0;i<sizeof(keys)-1;i++){x=82+(int)(i%8)*82;y=365+(int)(i/8)*48;if(i==e->key_selection)rect(p,w,h,x-8,y-6,68,38,0xFF78A9D1);{char one[2]={keys[i],0};text(p,w,h,x,y,one,0xFF20364C,2);}}text(p,w,h,78,(int)h-100,e->status,0xFF31506B,1);text(p,w,h,78,(int)h-72,e->rename_mode?"ARROWS EDIT NAME X TYPE SQUARE DELETE TRIANGLE RENAME":"ARROWS MOVE X TYPE SQUARE DELETE TRIANGLE SAVE",0xFF31506B,1);}
void wx_draw_media_center(u32*p,u32 w,u32 h,const WxMediaCenter*m){unsigned int i,start,end;int y;if(!p||!m)return;rect(p,w,h,60,45,(int)w-120,(int)h-110,0xFFF0F3F7);rect(p,w,h,60,45,(int)w-120,50,0xFF244E75);text(p,w,h,82,62,"MEDIA CENTER",0xFFFFFFFF,2);text(p,w,h,85,112,m->device_mode?"STORAGE DEVICES":"MEDIA LIBRARY",0xFF20364C,2);start=m->selected>=10?m->selected-9:0;end=start+10;if(end>m->count)end=m->count;for(i=start;i<end;i++){y=150+(int)(i-start)*54;if(i==m->selected)rect(p,w,h,78,y-8,(int)w-156,45,0xFFB8D3EA);rect(p,w,h,91,y,26,24,m->entries[i].is_dir?0xFFE3B44D:(m->entries[i].kind==1?0xFF4C9AC6:0xFF55A58B));text(p,w,h,132,y+6,m->entries[i].name,0xFF20364C,2);}text(p,w,h,85,(int)h-90,m->message,0xFF31506B,2);text(p,w,h,85,(int)h-62,"UP DOWN SELECT X OPEN O BACK START DESKTOP",0xFF31506B,1);}
void wx_draw_settings(u32*p,u32 w,u32 h,const WxSettings*s){if(!p||!s)return;rect(p,w,h,60,45,(int)w-120,(int)h-110,0xFFF0F3F7);rect(p,w,h,60,45,(int)w-120,50,0xFF244E75);text(p,w,h,82,62,"SYSTEM SETTINGS",0xFFFFFFFF,2);rect(p,w,h,78,138,(int)w-156,82,0xFFB8D3EA);text(p,w,h,100,160,"SCREEN BRIGHTNESS",0xFF20364C,2);{unsigned int i;for(i=0;i<5;i++)rect(p,w,h,460+(int)i*72,155,54,28,i<s->brightness?0xFF397FB4:0xFFB8C4D0);}text(p,w,h,100,270,"DISPLAY MODE",0xFF20364C,2);text(p,w,h,460,270,"CHANGE IN PS3 SYSTEM SETTINGS",0xFF687887,1);text(p,w,h,85,(int)h-90,"LEFT RIGHT CHANGE BRIGHTNESS",0xFF31506B,2);text(p,w,h,85,(int)h-62,"CIRCLE BACK - START DESKTOP",0xFF31506B,1);}
void wx_draw_windows_apps(u32*p,u32 w,u32 h,const WxWindowsApps*a){unsigned int i,start,end;int y;if(!p||!a)return;rect(p,w,h,48,32,(int)w-96,(int)h-64,0xFFF1F4F8);rect(p,w,h,48,32,(int)w-96,48,0xFF244E75);text(p,w,h,70,49,"WINDOWS EXE APPS",0xFFFFFFFF,2);text(p,w,h,72,100,"FOLDER: HDD0/WINDOWSX_APPS",0xFF20364C,2);start=a->selected>=10?a->selected-9:0;end=start+10;if(end>a->count)end=a->count;for(i=start;i<end;i++){y=145+(int)(i-start)*48;if(i==a->selected)rect(p,w,h,68,y-7,(int)w-136,40,0xFFB8D3EA);rect(p,w,h,82,y,28,24,0xFF4D78A0);text(p,w,h,124,y+5,a->entries[i].name,0xFF20364C,2);text(p,w,h,(int)w-390,y+5,a->entries[i].valid_pe?"PE FILE":"NOT PE",0xFF526B80,1);}if(!a->count)text(p,w,h,82,165,"NO EXE FILES FOUND",0xFF526B80,2);text(p,w,h,72,(int)h-112,a->status,0xFF31506B,1);text(p,w,h,72,(int)h-82,"X RESCAN  O BACK",0xFF31506B,1);text(p,w,h,72,(int)h-56,"DETECTION ONLY - WINDOWS RUNTIME NOT AVAILABLE",0xFF9A542D,1);}

void wx_draw_browser(u32*p,u32 w,u32 h,const WxWindowsBrowser*b){
    if(!p||!b)return;
    rect(p,w,h,42,28,(int)w-84,(int)h-56,0xFFF1F4F8);
    rect(p,w,h,42,28,(int)w-84,48,0xFF244E75);
    text(p,w,h,64,45,"WINDOWS BROWSER",0xFFFFFFFF,2);
    rect(p,w,h,64,92,(int)w-128,54,0xFFFFFFFF);
    rect(p,w,h,64,92,72,54,0xFF315F88);
    text(p,w,h,82,111,"GO",0xFFFFFFFF,2);
    rect(p,w,h,146,92,(int)w-228,54,0xFFFFFFFF);
    text(p,w,h,160,111,b->address,0xFF20364C,2);
    text(p,w,h,70,174,"ADDRESS KEYBOARD",0xFF20364C,2);
    {unsigned int i;int x,y;for(i=0;i<strlen(b->keys);i++){
        x=72+(int)(i%10)*78;y=214+(int)(i/10)*44;
        if(i==b->key_selection)rect(p,w,h,x-7,y-5,62,34,0xFF78A9D1);
        {char c[2]={b->keys[i],0};text(p,w,h,x,y,c,0xFF20364C,2);}
    }}
    rect(p,w,h,64,(int)h-124,(int)w-128,1,0xFFB8C4D0);
    text(p,w,h,70,(int)h-108,b->status,0xFF31506B,1);
    text(p,w,h,70,(int)h-78,"ARROWS SELECT  X TYPE  SQUARE DELETE  TRIANGLE GO",0xFF31506B,1);
    text(p,w,h,70,(int)h-54,"HTTP TEXT VIEWER - MODERN HTML / HTTPS NOT YET SUPPORTED",0xFF9A542D,1);
}

void wx_draw_screen_mirror(u32*p,u32 w,u32 h,const WxScreenMirror*m){
    if(!p||!m)return;
    rect(p,w,h,70,55,(int)w-140,(int)h-120,0xFFF1F4F8);
    rect(p,w,h,70,55,(int)w-140,54,0xFF244E75);
    text(p,w,h,96,75,"PS3 SCREEN MIRROR",0xFFFFFFFF,2);
    text(p,w,h,112,155,"ENTER THIS CODE IN THE ANDROID APP",0xFF20364C,2);
    rect(p,w,h,(int)w/2-210,215,420,118,0xFFDFEAF4);
    text(p,w,h,(int)w/2-174,252,m->pair_code,0xFF173B55,6);
    text(p,w,h,112,380,"PAIRING DISPLAY PREVIEW",0xFF31506B,2);
    text(p,w,h,112,420,"NETWORK VIDEO STREAM IS NOT ACTIVE YET",0xFF9A542D,2);
    text(p,w,h,112,(int)h-100,"CIRCLE BACK - START DESKTOP",0xFF31506B,1);
}
