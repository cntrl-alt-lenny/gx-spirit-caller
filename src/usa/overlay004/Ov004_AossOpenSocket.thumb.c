#pragma thumb on
#include "ov004_aoss.h"

extern int func_0206ee58(int family, int type, int protocol);

/* socket. */
int Ov004_AossOpenSocket(int family, int type, int protocol) {
    return func_0206ee58(family, type, protocol);
}
