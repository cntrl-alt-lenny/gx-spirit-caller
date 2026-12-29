#include "../game/vram_banks.h"
#include "../game/vram_reset.h"

extern int gGxSubObjExtPlttLoadBank;
void Vram_BeginSubSpritePaletteLoad(void) {
    gGxSubObjExtPlttLoadBank = GX_ResetBankForSubOBJExtPltt();
}
