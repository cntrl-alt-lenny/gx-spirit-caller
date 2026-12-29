#include "../game/dwc_backup.h"
#include <nitro/mi.h>

#include "../game/dwc_session.h"

/* Clears one page and marks it as empty. */
void initPage(DwcSettingsPage *pages, int index) {
    MIi_CpuClear16(0, &pages[index], sizeof(DwcSettingsPage));
    pages[index].status = DWC_PAGE_EMPTY;
}
