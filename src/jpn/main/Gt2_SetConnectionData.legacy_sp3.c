#include "../game/datagrams.h"

extern char data_02101438[];        /* "connection" */
extern char gGt2MainFileName[];        /* "gt2Main.c" */

void Gt2_SetConnectionData(Gt2Connection *connection, void *userData) {
    if (connection == 0) {
        Assert_Fail(data_02101438, gGt2MainFileName, 0, 0x19c);
    }
    connection->userData = userData;
}
