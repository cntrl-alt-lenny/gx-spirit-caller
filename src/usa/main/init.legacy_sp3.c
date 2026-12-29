#include <nitro/mi.h>

#include "../game/dwc_session.h"

extern int DWCi_AUTH_GetNewWiFiInfo(DwcConsoleId *id);
extern unsigned char *DWCi_BACKUPlConvWifiInfo(DwcConsoleId *id);

/* Clears the four pages, marks the three connections as empty and stores a new user ID in the
 * first two. */
int init(DwcSettingsPage *pages) {
    DwcConsoleId id;
    void *source;
    int i;

    MIi_CpuClear16(0, pages, DWC_SETTINGS_PAGES * sizeof(DwcSettingsPage));
    for (i = 0; i < DWC_CONNECTION_PAGES; i++) {
        pages[i].status = DWC_PAGE_EMPTY;
    }
    DWCi_AUTH_GetNewWiFiInfo(&id);
    source = DWCi_BACKUPlConvWifiInfo(&id);
    for (i = 0; i < 2; i++) {
        MI_CpuCopyBytes(source, pages->owner, sizeof(pages->owner));
        pages++;
    }
    return 0;
}
