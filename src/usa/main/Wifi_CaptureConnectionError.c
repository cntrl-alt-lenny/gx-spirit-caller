/* Wifi_CaptureConnectionError: P-9 early-return — kind-filter + helper call. */

extern int Dwc_UpdateConnectionStatus(void);
struct WifiSession;
extern int Wifi_CaptureError(struct WifiSession *session);

int Wifi_CaptureConnectionError(struct WifiSession *p) {
    int kind = Dwc_UpdateConnectionStatus();
    if (kind == 4) goto end;
    if (kind != 7 && kind != 8) goto end;
    if (Wifi_CaptureError(p) != 0) return -1;
end:
    return 0;
}
