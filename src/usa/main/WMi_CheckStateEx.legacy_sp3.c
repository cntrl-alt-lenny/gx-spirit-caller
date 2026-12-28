#include <nitro/os_cache.h>
#include <nitro/wm.h>

#include "../game/wireless_library.h"

/* Accept the current state if it appears in the list of allowed states. */
int WMi_CheckStateEx(int count, ...) {
    char *next;
    int result;
    unsigned short state;
    int check = WMi_CheckInitialized();
    if (check != 0) {
        return check;
    }
    DC_InvalidateRange(&gWmSystemWork->status->state, sizeof(gWmSystemWork->status->state));
    state = gWmSystemWork->status->state;
    next = (char *)((((int)&count) & ~3) + 4);
    result = WM_ERRCODE_ILLEGAL_STATE;
    if (count == 0) {
        return WM_ERRCODE_ILLEGAL_STATE;
    }
    do {
        next += 4;
        if (*(int *)(next - 4) == state) {
            result = WM_ERRCODE_SUCCESS;
        }
    } while (--count != 0);
    return result;
}
