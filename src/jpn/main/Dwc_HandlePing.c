/* Dwc_HandlePing: minimal pass-through thunk to DwcData_CallPingCallback. */

#include "../game/dwc_data.h"

struct Gt2Connection;

void Dwc_HandlePing(struct Gt2Connection *connection, int latency) {
    DwcData_CallPingCallback(connection, latency);
}
