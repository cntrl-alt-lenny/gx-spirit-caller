/* Wifi_CancelMatch: thunk to DwcMatch_RequestCancellation, which takes no argument. */

extern int DwcMatch_RequestCancellation(void);

int Wifi_CancelMatch(void *p) {
    return DwcMatch_RequestCancellation();
}
