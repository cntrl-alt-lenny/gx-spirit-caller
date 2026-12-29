#include "../game/datagrams.h"

int Gt2_CloseOnProtocolError(Gt2Connection *connection) {
    return Gt2_CloseAndNotify(connection, GT2_PROTOCOL_ERROR, GT2_CLOSED_PROTOCOL_ERROR);
}
