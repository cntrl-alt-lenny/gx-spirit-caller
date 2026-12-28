/* Wifi_CancelMatch: thunk to DwcMatch_RequestCancellation, which takes no argument. */

extern int DwcMatch_RequestCancellation(void);

struct WifiSession;
int Wifi_CancelMatch(struct WifiSession *p) {
    return DwcMatch_RequestCancellation();
}
