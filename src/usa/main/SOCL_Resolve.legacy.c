#include "../game/sockets.h"
#include <nitro/mi.h>

#define RESOLVE_RECV_SIZE 0xb68
#define RESOLVE_SEND_SIZE 0x466
#define RESOLVE_WORK_SIZE 0xfd0 /* both buffers, rounded up */

/* Looks up a host's address with a CpsSocket of its own. Returns 0 when it is not found. */
unsigned int SOCL_Resolve(char *name) {
    CpsSocket cps;
    char *work;
    unsigned int address;

    if (name == 0) {
        return 0;
    }
    work = gSoclConfig->alloc(RESOLVE_WORK_SIZE);
    if (work == 0) {
        return 0;
    }
    MI_CpuFill8(&cps, 0, sizeof(cps));
    cps.recvBuffer.data = work;
    cps.recvBuffer.size = RESOLVE_RECV_SIZE;
    cps.sendBuffer.data = work + RESOLVE_RECV_SIZE;
    cps.sendBuffer.size = RESOLVE_SEND_SIZE;
    CPS_SocRegister(&cps);
    address = CPS_Resolve(name);
    CPS_SocUnRegister();
    gSoclConfig->free(work);
    return address;
}
