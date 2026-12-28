#include "../game/vram_banks.h"

unsigned int Vram_GetBgExtPaletteBanks(void) {
    return gVramBankState[VRAM_USE_BG_EXT_PLTT];
}
