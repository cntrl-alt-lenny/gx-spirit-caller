/* Vram_EndSpritePaletteLoad: if gGxDmaChannel isn't the sentinel -1, notifies
 * MI_WaitDma with it. Always forwards gGxObjExtPlttBank to
 * GX_SetBankForOBJExtPltt, then clears both gGxObjExtPlttBank and gObjExtPlttAddress.
 */
#include "../game/gx_dma.h"
#include "../game/gx_banks.h"
#include "../game/scene2d.h"
#include <nitro/gx.h>
#include <nitro/mi.h>

void Vram_EndSpritePaletteLoad(void) {
    if (gGxDmaChannel != -1) {
        MI_WaitDma(gGxDmaChannel);
    }
    GX_SetBankForOBJExtPltt(gGxObjExtPlttBank);
    gGxObjExtPlttBank = 0;
    gObjExtPlttAddress = 0;
}
