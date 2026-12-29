enum {
    DWC_AP_USB = 6,
    DWC_AP_SHAP,
    DWC_AP_FREE_SPOT,
    DWC_AP_WAYPORT,
    DWC_AP_WFC
};

#include "../game/dwc_ap.h"
#include "../game/dwc_ap_scan.h"
#include "../game/dwc_session.h"

/* Kinds 0 to 2 use the saved keys and 3 to 5 use the alternate keys on the same pages. */
int DwcAp_FillOptionsForNetworkKind(DwcApWork *work, int kind, WepOptions *out) {
    DwcSettingsPage *page = work->pages;

    switch (kind) {
    case 2:
        page++;
    case 1:
        page++;
    case 0:
        out->mode = page->keyMode;
        MI_CpuCopyBytes(page->key, out->key, sizeof(page->key));
        break;
    case 5:
        page++;
    case 4:
        page++;
    case 3:
        out->mode = 1;
        MI_CpuCopyBytes(page->alternateKey, out->key, sizeof(page->alternateKey));
        out->key[sizeof(page->alternateKey)] = 0;
        break;
    case DWC_AP_USB:
        out->mode = 2;
        DwcAp_DeriveBytesFromName(work->found[work->joinIndex].ssid, out->key);
        break;
    case DWC_AP_SHAP:
        out->mode = 2;
        DwcAp_DeriveShapKey(work->found[work->joinIndex].ssid, out->key);
        break;
    case DWC_AP_FREE_SPOT:
    case DWC_AP_WAYPORT:
        break;
    }
    return out->mode != 0;
}
