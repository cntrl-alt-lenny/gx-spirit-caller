#include "../game/dwc_ap.h"

typedef unsigned char u8;
#include "../game/dwc_session.h"

static inline int copy(DwcApCandidate *out, u8 *src, int kind) {
    u8 length = 0;
    while (length < sizeof(out->ssid)) {
        if (src[length] == 0) {
            break;
        }
        out->ssid[length] = src[length];
        length++;
    }
    if (length != 0) {
        out->ssidLength = length;
        out->kind = kind;
        return 1;
    }
    return 0;
}

unsigned char DwcAp_CollectSavedNetworks(DwcApWork *work) {
    int i;
    u8 count = 0;
    DwcSettingsPage *page = work->pages;
    i = 0;
    DwcApCandidate *out = work->candidates;
    for (; i < DWC_CONNECTION_PAGES; i++, page++) {
        if (work->networkFilter == 0 || work->networkFilter == i + 1) {
            if (page->status != DWC_PAGE_EMPTY) {
                if (copy(out, page->ssid, i)) {
                    count++;
                    out++;
                }
                if (page->status == 1) {
                    if (copy(out, page->alternateSsid, i + DWC_CONNECTION_PAGES)) {
                        count++;
                        out++;
                    }
                }
            }
        }
    }
    return count;
}

