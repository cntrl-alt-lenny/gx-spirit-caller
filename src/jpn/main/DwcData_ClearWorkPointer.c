/* DwcData_ClearWorkPointer: zero-out leaf — *(int *)gDwcDataWork = 0. */

#include "../game/dwc_data.h"

extern char gDwcDataWork[];

void DwcData_ClearWorkPointer(void) {
    *(int *)gDwcDataWork = 0;
}
