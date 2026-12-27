#pragma thumb on
#include "ov004_aoss.h"

extern int SOC_OpenSocket(int family, int sel, int protocol);

/* socket. */
int Ov004_AossOpenSocket(int family, int type, int protocol) {
    return SOC_OpenSocket(family, type, protocol);
}
