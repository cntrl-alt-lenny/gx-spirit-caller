/* Wifi_CloseConnection: minimal pass-through thunk to Dwc_CloseConnection. */

extern void Dwc_CloseConnection(void);

void Wifi_CloseConnection(void *p) {
    Dwc_CloseConnection();
}
