/* Wifi_StepDisconnect: thunk to Dwc_StepDisconnect, which takes no argument. */

extern int Dwc_StepDisconnect(void);

int Wifi_StepDisconnect(void *p) {
    return Dwc_StepDisconnect();
}
