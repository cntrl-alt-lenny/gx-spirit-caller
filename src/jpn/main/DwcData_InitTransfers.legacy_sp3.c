#include "../game/dwc_data.h"
#include <nitro/mi.h>

#include "../game/dwc_match.h"

/* Clears the memory of the data transfers and sets the size of a piece. */
void DwcData_InitTransfers(void *transfers) {
    gDwcDataWork = transfers;
    MI_CpuFill8(transfers, 0, sizeof(DwcDataWork));
    gDwcDataWork->sendChunk = 0x5b9;
}
