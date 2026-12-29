#include "../game/gx_banks.h"
#include "../game/vram_banks.h"
#include "../game/vram_reset.h"

void Vram_BeginSubSpritePaletteLoad(void) {
    gGxSubObjExtPlttLoadBank = GX_ResetBankForSubOBJExtPltt();
}
