#include "screen_mirror.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

void wx_screen_mirror_init(WxScreenMirror *mirror) {
    unsigned int seed;
    if (!mirror) return;
    seed = (unsigned int)time(NULL) ^ (unsigned int)getpid();
    srand(seed);
    snprintf(mirror->pair_code, sizeof(mirror->pair_code), "%06u",
             100000U + (unsigned int)(rand() % 900000));
}
