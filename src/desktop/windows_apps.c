#include "windows_apps.h"
#include <stdio.h>
#include <string.h>
#include <strings.h>
#include <dirent.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <stdint.h>
#define WX_APPS_DIR "/dev_hdd0/WINDOWSX_APPS"
static unsigned short read_le16(const unsigned char *p) {
    return (unsigned short)((unsigned short)p[0] | ((unsigned short)p[1] << 8));
}
static unsigned int read_le32(const unsigned char *p) {
    return (unsigned int)p[0] | ((unsigned int)p[1] << 8) |
           ((unsigned int)p[2] << 16) | ((unsigned int)p[3] << 24);
}
static int inspect_pe(const char *path, unsigned short *machine) {
    FILE *f;
    unsigned char dos[64], sig[6];
    unsigned int peoff;
    if (machine) *machine = 0;
    f = fopen(path, "rb");
    if (!f) return 0;
    if (fread(dos, 1, sizeof(dos), f) != sizeof(dos) || dos[0] != 'M' || dos[1] != 'Z') {
        fclose(f); return 0;
    }
    peoff = read_le32(dos + 0x3c);
    if (peoff > 16U * 1024U * 1024U || fseek(f, (long)peoff, SEEK_SET) != 0 ||
        fread(sig, 1, sizeof(sig), f) != sizeof(sig)) {
        fclose(f); return 0;
    }
    fclose(f);
    if (sig[0] != 'P' || sig[1] != 'E' || sig[2] != 0 || sig[3] != 0) return 0;
    if (machine) *machine = read_le16(sig + 4);
    return 1;
}
void wx_apps_init(WxWindowsApps *apps) {
    if (!apps) return;
    memset(apps, 0, sizeof(*apps));
    wx_apps_scan(apps);
}
void wx_apps_scan(WxWindowsApps *apps) {
    DIR *dir;
    struct dirent *entry;
    struct stat st;
    char path[512];
    unsigned int found = 0;
    if (!apps) return;
    memset(apps->entries, 0, sizeof(apps->entries));
    apps->count = apps->selected = 0;
    mkdir(WX_APPS_DIR, 0777);
    dir = opendir(WX_APPS_DIR);
    if (!dir) {
        snprintf(apps->status, sizeof(apps->status), "CANNOT OPEN APPS FOLDER");
        return;
    }
    while ((entry = readdir(dir)) != NULL && found < WX_APPS_MAX) {
        size_t n = strlen(entry->d_name);
        if (n < 5 || strcasecmp(entry->d_name + n - 4, ".exe") != 0) continue;
        if (snprintf(path, sizeof(path), "%s/%s", WX_APPS_DIR, entry->d_name) >= (int)sizeof(path)) continue;
        if (stat(path, &st) != 0 || !S_ISREG(st.st_mode)) continue;
        strncpy(apps->entries[found].name, entry->d_name, WX_APPS_NAME - 1);
        apps->entries[found].valid_pe = inspect_pe(path, &apps->entries[found].machine);
        found++;
    }
    closedir(dir);
    apps->count = found;
    if (found) snprintf(apps->status, sizeof(apps->status), "FOUND %u EXE - INSPECTION ONLY", found);
    else snprintf(apps->status, sizeof(apps->status), "COPY EXE FILES TO HDD0/WINDOWSX_APPS");
}
void wx_apps_move(WxWindowsApps *apps, int delta) {
    if (!apps || !apps->count) return;
    if (delta < 0) apps->selected = apps->selected ? apps->selected - 1 : apps->count - 1;
    else apps->selected = (apps->selected + 1) % apps->count;
}