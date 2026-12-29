#include "../game/cps.h"
#include <nitro/os_thread.h>

void CPS_SocDup(OSThread *dst) {
    dst->socket = gOsThreadInfo.current->socket;
}
