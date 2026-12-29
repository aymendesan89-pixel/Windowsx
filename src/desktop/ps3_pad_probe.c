#include <io/pad.h>

#include "desktop_state.h"

/*
 * Read one changed input sample from controller port 0.
 * Return 1 when a supported button was detected, otherwise 0.
 * The caller initializes and shuts down pad I/O with ioPadInit/ioPadEnd.
 */
int wx_pad_read_key(WxKey *key)
{
    padData data;

    if (key == 0) {
        return 0;
    }

    data.len = 0;
    if (ioPadGetData(0, &data) != 0 || data.len == 0) {
        return 0;
    }

    if (data.BTN_UP) {
        *key = WX_KEY_UP;
    } else if (data.BTN_DOWN) {
        *key = WX_KEY_DOWN;
    } else if (data.BTN_START) {
        *key = WX_KEY_START;
    } else if (data.BTN_CIRCLE) {
        *key = WX_KEY_CANCEL;
    } else if (data.BTN_CROSS) {
        *key = WX_KEY_CONFIRM;
    } else {
        return 0;
    }

    return 1;
}
