#include "game/datagrams.h"

extern char data_02101518[];        /* "connection" */
extern char gGt2MainFileName[];        /* "gt2Main.c" */

void *Gt2_GetConnectionData(Gt2Connection *connection) {
    if (connection == 0) {
        Assert_Fail(data_02101518, gGt2MainFileName, 0, 0x1a3);
    }
    return connection->userData;
}
