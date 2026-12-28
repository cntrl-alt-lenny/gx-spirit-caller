/* Dwc_ClearConnections: zero two regions via Fill32 — `gDwcConnectionSlots` (128 bytes) and
 * `gDwcConnectionInfos` (256 bytes). Style A push + Style B pop = sp3 signature.
 */

#include <nitro/mi.h>

extern struct Gt2Connection *gDwcConnectionSlots[32];
extern char gDwcConnectionInfos[];

void Dwc_ClearConnections(void) {
    Fill32(0, gDwcConnectionSlots, 0x80);
    Fill32(0, gDwcConnectionInfos, 0x100);
}
