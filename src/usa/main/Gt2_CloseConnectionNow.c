/* Gt2_CloseConnectionNow: thunk — `Gt2_CloseConnection` with r1 = 1. The argument is the
 * connection, which its callers hold as a number. */
#include "../game/datagrams.h"

void Gt2_CloseConnectionNow(int a) {
    Gt2_CloseConnection((Gt2Connection *)a, 1);
}
