#include "../game/dwc_ap.h"
#include <runtime/string_compare.h>

#include "../game/dwc_session.h"

int DwcAp_FindApType(DwcApFound *rec, DwcApWork *work) {
    int kind;
    int i;
    unsigned char *cursor;
    unsigned char *name;
    unsigned int len;
    int count;
    unsigned char *key;
    if (rec->ssidLength == 0x20) {
        kind = DwcAp_GetUsbOrShapKind(rec);
        if (kind > 0) {
            return kind;
        }
    }
    count = work->foundCount;
    i = 0;
    if (i < count) {
        len = rec->ssidLength;
        cursor = (unsigned char *)work;
        name = (unsigned char *)work + (int)&((DwcApWork *)0)->found[0].ssid;
        key = rec->ssid;
        do {
            DwcApFound *entry = (DwcApFound *)(cursor + (int)&((DwcApWork *)0)->found);
            if (len == entry->ssidLength && strncmp(key, name, len) == 0) {
                return work->foundState[i].kind;
            }
            i++;
            /* Indexing found[i] merges the separate length and SSID cursors. */
            cursor += sizeof(DwcApFound);
            name += sizeof(DwcApFound);
        } while (i < count);
    }
    return -1;
}

