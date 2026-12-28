#include <nitro/os_thread.h>

extern OSThreadInfo gOsThreadInfo;

void CPS_SocDup(OSThread *dst) {
    dst->socket = gOsThreadInfo.current->socket;
}
