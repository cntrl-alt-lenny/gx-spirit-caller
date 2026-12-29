#include "../game/gt2_data.h"
#include "../game/datagrams.h"

void *Gt2_GetConnectionData(Gt2Connection *connection) {
    if (connection == 0) {
        Assert_Fail(gGt2MainConnectionAssertText, gGt2MainFileName, 0, 0x1a3);
    }
    return connection->userData;
}
