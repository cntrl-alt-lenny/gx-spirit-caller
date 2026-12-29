#include "../game/dwc_ap.h"
#include "../game/dwc_ap_scan.h"
#include <runtime/string_compare.h>

#include "../game/dwc_session.h"

int DwcAp_GetSsidType(DwcApFound *rec, int n, DwcApCandidate *items) {
    int r;
    int i;
    unsigned int len;
    unsigned char key;
    unsigned char *name;

    if (rec->ssidLength == 0x20) {
        r = DwcAp_GetUsbOrShapKind(rec);
        if (r > 0) {
            return r;
        }
    }
    i = 0;
    if (i < n) {
        len = rec->ssidLength;
        name = rec->ssid;
        key = len;
        do {
            if (key == items->ssidLength && strncmp(name, items->ssid, len) == 0) {
                return items->kind;
            }
            i++;
            items++;
        } while (i < n);
    }
    return -1;
}
