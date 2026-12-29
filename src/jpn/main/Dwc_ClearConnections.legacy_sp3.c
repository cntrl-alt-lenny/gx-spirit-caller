#include "../game/dwc_connections.h"
#include <nitro/mi.h>

extern struct Gt2Connection *gDwcConnectionSlots[32];
extern char gDwcConnectionInfos[];

void Dwc_ClearConnections(void) {
    Fill32(0, gDwcConnectionSlots, 0x80);
    Fill32(0, gDwcConnectionInfos, 0x100);
}
