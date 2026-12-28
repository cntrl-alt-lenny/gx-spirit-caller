#include "../game/datagrams.h"

/* The other side says that the connection does not exist any more: close it here too. */
int Gt2_HandleDisconnectNotice(Gt2Connection *connection) {
    int state = connection->state;

    if (state == GT2_STATE_CLOSED) {
        return 1;
    }
    if (Gt2_CloseAndNotify(connection, GT2_REJECTED,
                           state == GT2_STATE_CLOSING ? GT2_CLOSED_HERE : GT2_CLOSED_THERE)
        == 0) {
        return 0;
    } else {
        return 1;
    }
}
