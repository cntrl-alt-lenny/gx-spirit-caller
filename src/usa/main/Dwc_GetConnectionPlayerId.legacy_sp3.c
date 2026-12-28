#include "../game/dwc_match.h"

struct Gt2Connection;
extern void *Gt2_GetConnectionData(struct Gt2Connection *connection);

unsigned char Dwc_GetConnectionPlayerId(void *connection) {
    return ((DwcConnectionInfo *)Gt2_GetConnectionData(connection))->playerId;
}
