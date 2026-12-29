#include "../game/buddy_service.h"
#include "../game/system_start.h"
#include "../game/network_text.h"

#include <nitro/os_time.h>

extern unsigned long long _ll_udiv(unsigned long long a, unsigned long long b);

int Gs_GetSeconds(int *out) {
    long long v;
    int result;

    if (Os_IsTickInitialised() != 1) {
        Assert_Fail(gGsTickAssertText, gGsNonportFileName, 0, 0x667);
    }

    v = OS_GetTick();
    v <<= 6;
    result = _ll_udiv(v, 0x01ff6210);

    if (out != 0) {
        *out = result;
    }
    return result;
}
