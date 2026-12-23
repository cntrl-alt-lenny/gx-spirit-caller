/* Ov015_SelectVramBankSub: VRAM-bank selector (sub engine) — dispatch the 8 bank-
 * setup helpers by selector, returning the chosen helper's result (0 for out-of-
 * range). Sibling of 021b2a08 (ov015_core.h). */
#include <nitro/g2.h>

int Ov015_SelectVramBankSub(int sel) {
    switch (sel) {
    case 0:
        return G2_GetBG0ScrPtr();
    case 1:
        return G2_GetBG1ScrPtr();
    case 2:
        return G2_GetBG2ScrPtr();
    case 3:
        return G2_GetBG3ScrPtr();
    case 4:
        return G2S_GetBG0ScrPtr();
    case 5:
        return G2S_GetBG1ScrPtr();
    case 6:
        return G2S_GetBG2ScrPtr();
    case 7:
        return G2S_GetBG3ScrPtr();
    default:
        return 0;
    }
}
