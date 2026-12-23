#include <nitro/g2.h>

int func_ov010_021b2b08(int which) {
    switch (which) {
    case 0: return G2_GetBG0CharPtr();
    case 1: return G2_GetBG1CharPtr();
    case 2: return G2_GetBG2CharPtr();
    case 3: return G2_GetBG3CharPtr();
    case 4: return Vram_GetBankBaseCD();
    case 5: return Vram_GetBankBaseE();
    case 6: return G2S_GetBG2CharPtr();
    case 7: return G2S_GetBG3CharPtr();
    default: return 0;
    }
}
