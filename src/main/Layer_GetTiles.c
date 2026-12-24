/* Layer_GetTiles: jump-table dispatch (cmp #9). Cases 4 and 9 return integer
 * constants (0x6400000 / 0x6600000); the rest tail-call helpers; default 0. */

#include <nitro/g2.h>

int Layer_GetTiles(int sel) {
    switch (sel) {
    case 0: return G2_GetBG0CharPtr();
    case 1: return G2_GetBG1CharPtr();
    case 2: return G2_GetBG2CharPtr();
    case 3: return G2_GetBG3CharPtr();
    case 4: return 0x6400000;
    case 5: return Vram_GetBankBaseCD();
    case 6: return Vram_GetBankBaseE();
    case 7: return G2S_GetBG2CharPtr();
    case 8: return G2S_GetBG3CharPtr();
    case 9: return 0x6600000;
    }
    return 0;
}
