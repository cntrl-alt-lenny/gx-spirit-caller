#pragma thumb on
#include "../game/gs_sockets.h"
#include "ov004_aoss.h"

/* socket. */
int Ov004_AossOpenSocket(int family, int type, int protocol) {
    return SOC_OpenSocket(family, type, protocol);
}
