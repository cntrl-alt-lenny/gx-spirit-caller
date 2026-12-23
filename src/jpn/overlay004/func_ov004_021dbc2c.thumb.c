#pragma thumb on
#include "ov004_aoss.h"
/* recvfrom. */
extern int func_0206ed08(int socket, void *buf, int size, int flags, AossSockaddr *from);
int func_ov004_021dbc2c(int socket, void *buf, int size, int flags, AossSockaddr *from, int *fromLength) {
    from->length = *fromLength;
    return func_0206ed08(socket, buf, size, flags, from);
}
