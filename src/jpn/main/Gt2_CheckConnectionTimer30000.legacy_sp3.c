#include "../game/datagrams.h"

/* Sends a keep-alive message if the last attempt to send was a while ago. */
int Gt2_CheckConnectionTimer30000(Gt2Connection *connection, int now) {
    int elapsed;

    elapsed = now - connection->lastSendTime;
    if ((unsigned int)elapsed > GT2_KEEP_ALIVE_MSEC && Gt2_SendKeepAlive(connection) == 0) {
        return 0;
    }
    return 1;
}
