#pragma thumb on
#include "ov004_aoss.h"
/* bind. The library takes the length from the address itself. */
extern int func_0206eea0(int socket, AossSockaddr *address);
int func_ov004_021dbdc4(int socket, AossSockaddr *address, int length) {
    address->length = length;
    return func_0206eea0(socket, address);
}
