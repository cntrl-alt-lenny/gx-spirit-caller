#include "../game/display_tables.h"

/* The selected banks, both addresses and the first block size in bytes. */
extern int gGxLoadTexBanks;
extern int gGxLoadTexFirstAddr;
extern int gGxLoadTexSecondAddress;
extern int gGxTexFirstBlockSize;
extern int Vram_ResetTextureBanks(void);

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
