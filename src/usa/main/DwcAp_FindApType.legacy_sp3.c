#include <runtime/string_compare.h>

#include "../game/dwc_session.h"

extern int DwcAp_GetUsbOrShapKind(DwcApFound *rec);
int DwcAp_FindApType(DwcApFound *rec, DwcApWork *g) {
    int r;
    int i;
    DwcApWork *cursor;
    unsigned char *name;
    unsigned int len;
    int count;
    unsigned char *key;
    if (rec->ssidLength == 0x20) {
        r = DwcAp_GetUsbOrShapKind(rec);
        if (r > 0) return r;
    }
    count = g->foundCount;
    i = 0;
    if (i < count) {
        len = rec->ssidLength;
        cursor = g;
        name = g->found[0].ssid;
        key = rec->ssid;
        do {
            if (len == cursor->found[0].ssidLength && strncmp(key, name, len) == 0)
                return g->foundState[i].kind;
            i++;
            cursor = (DwcApWork *)((unsigned char *)cursor + 0xc0);
            name += 0xc0;
        } while (i < count);
    }
    return -1;
}

