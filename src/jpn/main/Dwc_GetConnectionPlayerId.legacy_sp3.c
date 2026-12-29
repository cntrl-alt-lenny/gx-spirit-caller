#include "../game/datagrams.h"
#include "../game/dwc_status.h"
#include "../game/dwc_match.h"

struct Gt2Connection;

unsigned char Dwc_GetConnectionPlayerId(void *connection) {
    return ((DwcConnectionInfo *)Gt2_GetConnectionData(connection))->playerId;
}
