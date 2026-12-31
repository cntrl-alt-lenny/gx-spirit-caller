#include "../game/dwc_slots.h"
#include "../game/dwc_connection_info.h"
#include "../game/dwc_connections.h"
#include <nitro/mi.h>

void Dwc_ClearConnections(void) {
    Fill32(0, gDwcConnectionSlots, 0x80);
    Fill32(0, gDwcConnectionInfos, sizeof(gDwcConnectionInfos));
}
