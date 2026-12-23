#pragma thumb on
#include "ov004_aoss.h"
/* sendto. */
extern int func_0206ec58(int socket, const void *buf, int length, int flags, AossSockaddr *to);
int func_ov004_021dbbc8(int socket, const void *buf, int length, int flags, AossSockaddr *to, int toLength) {
    to->length = toLength;
    return func_0206ec58(socket, buf, length, flags, to);
}
