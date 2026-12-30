#include "windows_browser.h"
#include <string.h>
static const char wx_browser_keys[]="ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789-._/:?&=%";
void wx_browser_init(WxWindowsBrowser *b){
    if(!b)return;
    memset(b,0,sizeof(*b));
    b->keys=wx_browser_keys;
    strcpy(b->address,"http://example.com/");
    strcpy(b->status,"Enter an HTTP address. Network loading is the next implementation step.");
}
void wx_browser_move(WxWindowsBrowser *b,int delta){
    unsigned int count=(unsigned int)strlen(wx_browser_keys);
    if(!b||!count)return;
    b->key_selection=(b->key_selection+count+(unsigned int)(delta+(int)count))%count;
}
void wx_browser_type(WxWindowsBrowser *b){
    size_t n;
    if(!b||!b->keys)return;
    n=strlen(b->address);
    if(n+1<sizeof(b->address)){b->address[n]=b->keys[b->key_selection];b->address[n+1]=0;}
}
void wx_browser_backspace(WxWindowsBrowser *b){
    size_t n;if(!b)return;n=strlen(b->address);if(n)b->address[n-1]=0;
}
void wx_browser_go(WxWindowsBrowser *b){
    if(!b)return;
    if(strncmp(b->address,"http://",7)!=0){
        strcpy(b->status,"Only http:// addresses are accepted in this first stage.");
        return;
    }
    strcpy(b->status,"Address accepted. HTTP networking and page rendering are being added next.");
}
