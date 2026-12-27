#pragma thumb on
#include "ov004_aoss.h"

extern int SOC_BindSocket(int socket, AossSockaddr *src);

/* bind. The library takes the length from the address itself. */
int Ov004_AossBind(int socket, AossSockaddr *address, int length) {
    address->length = length;
    return SOC_BindSocket(socket, address);
}
