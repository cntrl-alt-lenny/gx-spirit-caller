/* Makes the extended background palettes of the sub screen writable; Vram_EndSubBgPaletteLoad gives
 * them back. */
#include "game/gx_banks.h"
#include "game/vram_banks.h"
#include "game/vram_reset.h"

void Vram_BeginSubBgPaletteLoad(void) {
    gGxSubBgExtPlttSavedBank = GX_ResetBankForSubBGExtPltt();
}
