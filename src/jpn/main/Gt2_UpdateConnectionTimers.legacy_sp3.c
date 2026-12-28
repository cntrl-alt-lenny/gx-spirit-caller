#include "../game/datagrams.h"

/* Runs the timers of one connection. Returns 0 as soon as one of them does: the caller must then
 * stop. */
int Gt2_UpdateConnectionTimers(Gt2Connection *connection, int now) {
    if (Gt2_CheckConnectTimeout(connection, now) == 0) {
        return 0;
    }
    if (Gt2_CheckConnectionTimer30000(connection, now) == 0) {
        return 0;
    }
    if (Gt2_RetryTimedOutMessages(connection, now) == 0) {
        return 0;
    }
    return Gt2_CheckDelayedAck(connection, now) != 0;
}
