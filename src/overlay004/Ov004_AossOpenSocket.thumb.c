#pragma thumb on
#include "ov004_aoss.h"

extern int func_0206eecc(int family, int type, int protocol);

/* socket. */
int Ov004_AossOpenSocket(int family, int type, int protocol) {
    return func_0206eecc(family, type, protocol);
}
