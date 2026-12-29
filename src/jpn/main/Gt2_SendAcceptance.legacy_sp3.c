#include "../game/datagrams.h"

struct Gt2Connection;
struct Gt2Connection;

int Gt2_SendAcceptance(struct Gt2Connection *connection) {
    int local;

    if (Gt2_BeginReliableMessage(connection, 4, 7, &local) == 0) {
        return 0;
    }
    if (local != 0) {
        return 1;
    }
    return Gt2_SendLastQueuedMessage(connection) != 0;
}
