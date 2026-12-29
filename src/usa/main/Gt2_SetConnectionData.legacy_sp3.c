#include "../game/gt2_data.h"
#include "../game/datagrams.h"

void Gt2_SetConnectionData(Gt2Connection *connection, void *userData) {
    if (connection == 0) {
        Assert_Fail(gGt2MainConnectionAssertText, gGt2MainFileName, 0, 0x19c);
    }
    connection->userData = userData;
}
