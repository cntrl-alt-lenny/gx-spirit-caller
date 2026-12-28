#include <nitro/mi.h>
#include "../game/dwc_session.h"

extern void *DwcAp_GetWorkBlock(int sel);

/* Copies a settings page, up to DwcSettingsPage.owner, into the search work. */
void DwcAp_CopyTestSettings(int index, void *page) {
    DwcApWork *work = DwcAp_GetWorkBlock(0x10);

    Copy32(page, &work->pages[index], 0xf0);
}
