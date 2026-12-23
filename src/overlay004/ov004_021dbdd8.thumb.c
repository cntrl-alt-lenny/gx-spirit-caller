#pragma thumb on
#include "ov004_aoss.h"
/* setsockopt: the socket library has no options, so this one does nothing and
 * its result is never negative. */
int func_ov004_021dbdd8(int socket, int level, int option, const void *value, int length) {
    return socket;
}
