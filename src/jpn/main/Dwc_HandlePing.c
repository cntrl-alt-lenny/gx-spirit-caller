/* Dwc_HandlePing: minimal pass-through thunk to DwcData_CallPingCallback. */

struct Gt2Connection;

extern void DwcData_CallPingCallback(void *connection, int latency);

void Dwc_HandlePing(struct Gt2Connection *connection, int latency) {
    DwcData_CallPingCallback(connection, latency);
}
