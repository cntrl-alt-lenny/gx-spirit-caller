/* func_ov002_02204d78: bail if Ov002_CountActiveCards(0x135D) fires, else report
 * Ov002_LacksPlayerEffect1A1B(bit0) nonzero. */
#include "ov002_core.h"

extern int Ov002_CountActiveCards(int code);
extern int Ov002_LacksPlayerEffect1A1B(int bit);

int func_ov002_02204d78(struct Ov002Self *self, int unused1) {
    if (Ov002_CountActiveCards(0x135D) != 0)
        return 0;
    return Ov002_LacksPlayerEffect1A1B(self->b0) != 0;
}
