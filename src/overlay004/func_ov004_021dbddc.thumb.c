#pragma thumb on
#include "ov004_aoss.h"
/* sendto. */
extern int SOC_SendTo(int socket, const void *buf, int length, int flags, AossSockaddr *to);
int func_ov004_021dbddc(int socket, const void *buf, int length, int flags, AossSockaddr *to, int toLength) {
    to->length = toLength;
    return SOC_SendTo(socket, buf, length, flags, to);
}
