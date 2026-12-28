/* Wifi_StepDisconnect: thunk to Dwc_StepDisconnect, which takes no argument. */

extern int Dwc_StepDisconnect(void);

struct WifiSession;
int Wifi_StepDisconnect(struct WifiSession *p) {
    return Dwc_StepDisconnect();
}
