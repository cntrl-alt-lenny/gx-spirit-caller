#include "../game/dwc_session.h"

extern void MI_CpuCopyBytes(const void *src, void *dst, unsigned int n);
extern void DwcAp_DeriveBytesFromName(void *p, void *out);
extern void DwcAp_DeriveShapKey(void *arg0, void *arg1);

int DwcAp_FillOptionsForNetworkKind(DwcApWork *g, int kind, WepOptions *out) {
    DwcSettingsPage *r = g->pages;

    switch (kind) {
    case 2:
        r++;
    case 1:
        r++;
    case 0:
        out->mode = r->keyMode;
        MI_CpuCopyBytes(r->key, out->key, 0x50);
        break;
    case 5:
        r++;
    case 4:
        r++;
    case 3:
        out->mode = 1;
        MI_CpuCopyBytes(r->alternateKey, out->key, 0x14);
        out->key[0x14] = 0;
        break;
    case 6:
        out->mode = 2;
        DwcAp_DeriveBytesFromName(g->found[g->joinIndex].ssid, out->key);
        break;
    case 7:
        out->mode = 2;
        DwcAp_DeriveShapKey(g->found[g->joinIndex].ssid, out->key);
        break;
    case 8:
    case 9:
        break;
    }
    return out->mode != 0;
}
