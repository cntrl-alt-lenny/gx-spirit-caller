#include "../game/dwc_search.h"
#include "../game/network_text.h"

#include <nitro/os_format.h>

extern char gDwcMatchSearchFilterFormat[];

int DwcMatch_FormatSearchFilter(char *buf, int pid, int players, int type) {
    return OS_SNPrintf((signed char *)buf, 0x100, (const signed char *)gDwcMatchSearchFilterFormat,
                gDwcMatchVersionKey, 3, gDwcMatchPidKey, pid, players, players,
                gDwcMatchTypeKey, type, gDwcMatchReservationKey, gDwcMatchPidKey);
}
