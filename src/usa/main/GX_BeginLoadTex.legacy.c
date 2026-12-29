#include "../game/vram_reset.h"
#include "../game/texture_load.h"
#include "../game/display_tables.h"

/* Takes the texture banks to the processor, so that GX_LoadTex can write to them. */
void GX_BeginLoadTex(void) {
    int banks = Vram_ResetTextureBanks();
    int firstAddr = gGxTextureBankLoadTable[banks].firstAddr;
    int secondAddr = gGxTextureBankLoadTable[banks].secondAddr;
    int firstBlockSize = gGxTextureBankLoadTable[banks].firstBlockSize;

    gGxLoadTexBanks = banks;
    gGxLoadTexFirstAddr = firstAddr << 12;
    gGxLoadTexSecondAddress = secondAddr << 12;
    gGxTexFirstBlockSize = firstBlockSize << 12;
}
