#include "../game/dwc_match.h"

extern void GsBrowser_FreeBrowser(struct GsBrowser *browser);
extern void GsNat_FreeNegotiations(void);
extern void Dwc_FreeMemory(int kind, void *memory, int size);
extern void DwcMatch_ClearSearchKeys(void);

/* Ends matching: frees the server list, the search filter and the added keys. */
void DwcMatch_StopSearch(void) {
    char *filter;

    if (DWC_MATCH == 0) {
        return;
    }

    if (DWC_MATCH->browser != 0) {
        GsBrowser_FreeBrowser(DWC_MATCH->browser);
        DWC_MATCH->browser = 0;
    }

    GsNat_FreeNegotiations();
    DwcMatch_SetState(DWC_STATE_NONE);

    filter = gDwcMatchExtraFilter;
    if (filter != 0) {
        Dwc_FreeMemory(4, filter, 0);
        gDwcMatchExtraFilter = 0;
    }

    DwcMatch_ClearSearchKeys();
    DWC_MATCH->unk18 = 1;
}
