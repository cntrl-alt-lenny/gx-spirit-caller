#include "../game/server_browser.h"
#include "../game/system_start.h"
#include "../game/network_text.h"

#include <nitro/os_time.h>

extern unsigned long long _ll_udiv(unsigned long long a, unsigned long long b);

int Gs_GetMilliseconds(void) {
    long long v;

    if (Os_IsTickInitialised() != 1) {
        Assert_Fail(gGsTickAssertText, gGsNonportFileName, 0, 0x109);
    }

    v = OS_GetTick();
    v <<= 6;
    return _ll_udiv(v, 0x82ea);
}
