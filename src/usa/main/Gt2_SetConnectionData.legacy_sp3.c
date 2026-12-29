#include "../game/datagrams.h"

extern char gGt2MainConnectionAssertText[];        /* "connection" */
extern char gGt2MainFileName[];        /* "gt2Main.c" */

void Gt2_SetConnectionData(Gt2Connection *connection, void *userData) {
    if (connection == 0) {
        Assert_Fail(gGt2MainConnectionAssertText, gGt2MainFileName, 0, 0x19c);
    }
    connection->userData = userData;
}
