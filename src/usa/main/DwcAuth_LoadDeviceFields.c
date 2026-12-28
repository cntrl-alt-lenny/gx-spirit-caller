#include "../game/dwc_http.h"

int DwcAuth_LoadDeviceFields(DwcAuthDeviceFields *out) {
    /* The bytes need 0x18 of stack; the record itself is 0x14. */
    struct {
        DwcWifiInfo info;
        int unused;
    } frame;
    DWCi_BM_GetWiFiInfo(&frame.info);
    return DwcAuth_FormatDeviceFields(out, &frame.info);
}
