#include "settings.h"
void wx_settings_init(WxSettings *s){if(!s)return;s->selected=0;s->brightness=4;}
void wx_settings_move(WxSettings *s,int d){if(!s)return;s->selected=(s->selected+(d<0?1:1))%2;}
void wx_settings_adjust(WxSettings *s,int d){if(!s||s->selected!=0)return;if(d<0&&s->brightness>1)--s->brightness;else if(d>0&&s->brightness<5)++s->brightness;}
void wx_settings_apply(const WxSettings *s,u32 *p,u32 w,u32 h){u32 i;unsigned int f;if(!s||!p)return;f=s->brightness*25;for(i=0;i<w*h;i++){u32 c=p[i],r=(c>>16)&255,g=(c>>8)&255,b=c&255;r=r*f/100;g=g*f/100;b=b*f/100;p[i]=(c&0xFF000000)|(r<<16)|(g<<8)|b;}}
