#include "media_center.h"
#include <dirent.h>
#include <sys/stat.h>
#include <stdio.h>
#include <string.h>
#include <ctype.h>

static const char *devices[] = {"/dev_hdd0", "/dev_usb000", "/dev_usb001", "/dev_usb002"};
static int ext_equal(const char *name, const char *ext) {
    const char *dot = strrchr(name, '.');
    if (!dot) return 0;
    while (*dot && *ext) {
        if (tolower((unsigned char)*dot) != tolower((unsigned char)*ext)) return 0;
        ++dot; ++ext;
    }
    return *dot == 0 && *ext == 0;
}
static int media_kind(const char *name) {
    static const char *video[] = {".mp4", ".avi", ".mkv", ".mpg", ".mpeg", ".m4v", ".mov", ".wmv"};
    static const char *audio[] = {".mp3", ".wav", ".ogg", ".flac", ".aac", ".m4a"};
    unsigned int i;
    for (i = 0; i < sizeof(video)/sizeof(video[0]); ++i) if (ext_equal(name, video[i])) return 1;
    for (i = 0; i < sizeof(audio)/sizeof(audio[0]); ++i) if (ext_equal(name, audio[i])) return 2;
    return 0;
}
static void add_entry(WxMediaCenter *m, const char *name, int is_dir, int kind) {
    unsigned int i;
    if (m->count >= WX_MEDIA_MAX_ENTRIES) return;
    i = m->count++;
    strncpy(m->entries[i].name, name, WX_MEDIA_NAME - 1);
    m->entries[i].name[WX_MEDIA_NAME - 1] = 0;
    m->entries[i].is_dir = is_dir;
    m->entries[i].kind = kind;
}
void wx_media_init(WxMediaCenter *m) {
    if (!m) return;
    memset(m, 0, sizeof(*m));
    m->device_mode = 1;
    strcpy(m->path, "STORAGE DEVICES");
    wx_media_refresh(m);
}
void wx_media_refresh(WxMediaCenter *m) {
    DIR *d;
    struct dirent *e;
    struct stat st;
    char full[512];
    unsigned int i;
    if (!m) return;
    m->count = 0;
    m->selected = 0;
    if (m->device_mode) {
        for (i = 0; i < sizeof(devices)/sizeof(devices[0]); ++i) {
            d = opendir(devices[i]);
            if (d) { closedir(d); add_entry(m, devices[i], 1, 0); }
        }
        strcpy(m->message, m->count ? "SELECT STORAGE - X OPEN" : "NO STORAGE DEVICE FOUND");
        return;
    }
    d = opendir(m->path);
    if (!d) { strcpy(m->message, "CANNOT OPEN FOLDER"); return; }
    strcpy(m->message, "FOLDERS AND MEDIA FILES");
    while ((e = readdir(d)) != 0) {
        int kind;
        if (!strcmp(e->d_name, ".") || !strcmp(e->d_name, "..")) continue;
        if (snprintf(full, sizeof(full), "%s/%s", m->path, e->d_name) >= (int)sizeof(full)) continue;
        if (stat(full, &st) != 0) continue;
        if (S_ISDIR(st.st_mode)) add_entry(m, e->d_name, 1, 0);
        else if ((kind = media_kind(e->d_name)) != 0) add_entry(m, e->d_name, 0, kind);
    }
    closedir(d);
    if (!m->count) strcpy(m->message, "NO VIDEO OR AUDIO FILES HERE");
}
void wx_media_move(WxMediaCenter *m, int direction) {
    if (!m || !m->count) return;
    if (direction < 0) m->selected = (m->selected + m->count - 1) % m->count;
    else m->selected = (m->selected + 1) % m->count;
}
void wx_media_activate(WxMediaCenter *m) {
    char next[256];
    DIR *d;
    if (!m || m->selected >= m->count) return;
    if (m->device_mode) {
        strncpy(next, m->entries[m->selected].name, sizeof(next)-1);
        next[sizeof(next)-1] = 0;
        d = opendir(next);
        if (!d) { strcpy(m->message, "DEVICE NOT READY"); return; }
        closedir(d);
        strncpy(m->path, next, sizeof(m->path)-1);
        m->path[sizeof(m->path)-1] = 0;
        m->device_mode = 0;
        wx_media_refresh(m);
        return;
    }
    if (m->entries[m->selected].is_dir) {
        if (snprintf(next, sizeof(next), "%s/%s", m->path, m->entries[m->selected].name) >= (int)sizeof(next)) {
            strcpy(m->message, "PATH TOO LONG"); return;
        }
        d = opendir(next);
        if (!d) { strcpy(m->message, "CANNOT OPEN FOLDER"); return; }
        closedir(d);
        strncpy(m->path, next, sizeof(m->path)-1);
        m->path[sizeof(m->path)-1] = 0;
        wx_media_refresh(m);
    } else {
        strcpy(m->message, m->entries[m->selected].kind == 1 ?
               "VIDEO SELECTED - PLAYER NOT ADDED" : "AUDIO SELECTED - PLAYER NOT ADDED");
    }
}
void wx_media_parent(WxMediaCenter *m) {
    char *slash;
    if (!m || m->device_mode) return;
    slash = strrchr(m->path, '/');
    if (!slash || slash == m->path) {
        m->device_mode = 1;
        strcpy(m->path, "STORAGE DEVICES");
    } else *slash = 0;
    wx_media_refresh(m);
}
