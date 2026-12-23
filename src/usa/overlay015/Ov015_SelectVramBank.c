/* Ov015_SelectVramBank: VRAM-bank selector — dispatch the 8 bank-setup helpers by
 * selector, returning the chosen helper's result (0 for out-of-range). One of a
 * 2-member family differing only in the 8 dispatched helpers (ov015_core.h). */
#include <nitro/g2.h>

int Ov015_SelectVramBank(int sel) {
    switch (sel) {
    case 0:
        return G2_GetBG0CharPtr();
    case 1:
        return G2_GetBG1CharPtr();
    case 2:
        return G2_GetBG2CharPtr();
    case 3:
        return G2_GetBG3CharPtr();
    case 4:
        return Vram_GetBankBaseCD();
    case 5:
        return Vram_GetBankBaseE();
    case 6:
        return G2S_GetBG2CharPtr();
    case 7:
        return G2S_GetBG3CharPtr();
    default:
        return 0;
    }
}
