#pragma thumb on
#include "ov004_aoss.h"

extern int func_0206eea0(int socket, AossSockaddr *address);

/* bind. The library takes the length from the address itself. */
int Ov004_AossBind(int socket, AossSockaddr *address, int length) {
    address->length = length;
    return func_0206eea0(socket, address);
}
