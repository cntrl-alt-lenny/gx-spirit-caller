#include "../game/datagrams.h"

/* Called for every connection in the table until it returns 0: checks its timers, and removes it if
 * it is closed and nobody needs it. */
int Gt2_UpdateOneConnection(void *entry, void *arg) {
    Gt2Connection **item = entry;
    int *now = arg;
    Gt2Connection *connection = *item;
    int time = *now;

    if (connection->state != GT2_STATE_CLOSED) {
        if (Gt2_UpdateConnectionTimers(connection, time) == 0) {
            return 0;
        }
    }
    if (connection->state == GT2_STATE_CLOSED && connection->isDecisionPending == 0
        && connection->useCount == 0) {
        Gt2_TryRemoveConnection(connection);
    }
    return 1;
}
