#include "../game/gs_sockets.h"
#include "../game/sockets.h"

/* Returns a new stream socket when sel is 1, otherwise a datagram socket. */
int SOC_OpenSocket(int family, int sel, int protocol) {
    if (sel == 1) {
        return SOCL_CreateSocket(&gSoclSocketConfig);
    } else {
        return SOCL_CreateSocket(&gSoclDatagramSocketConfig);
    }
}
