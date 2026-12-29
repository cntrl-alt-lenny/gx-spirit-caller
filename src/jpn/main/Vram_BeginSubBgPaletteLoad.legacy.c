/* Vram_BeginSubBgPaletteLoad: StyleA thunk — global = helper(). (.legacy.c sp2p3) */
#include "../game/vram_banks.h"
#include "../game/vram_reset.h"

extern int gGxSubBgExtPlttSavedBank;
void Vram_BeginSubBgPaletteLoad(void) {
    gGxSubBgExtPlttSavedBank = GX_ResetBankForSubBGExtPltt();
}
