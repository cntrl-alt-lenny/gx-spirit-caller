#include "../game/datagrams.h"

extern int Gt2_AcceptConnection(Gt2Connection *connection, Gt2Callbacks *callbacks);

int Gt2_AcceptAttempt(Gt2Connection *connection, Gt2Callbacks *callbacks) {
    return Gt2_AcceptConnection(connection, callbacks);
}
