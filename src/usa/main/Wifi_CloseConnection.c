/* Wifi_CloseConnection: minimal pass-through thunk to Dwc_CloseConnection. */

#include "../game/dwc_connections.h"
#include "../game/wifi_link.h"

void Wifi_CloseConnection(void *p) {
    Dwc_CloseConnection();
}
