/* func_ov002_02204b2c: gate on Ov002_CountActiveCards(0x135d)==0 and
 * Ov002_LacksPlayerEffect1A1B(self->b0)!=0, then return 1 iff
 * Ov002_SlotHasEffect(self->b0, self's 5-bit field at bits1-5, 0x152a)
 * returns 0. */
#include "ov002_core.h"
extern int Ov002_CountActiveCards(int a);
extern int Ov002_LacksPlayerEffect1A1B(int bit0);
extern int Ov002_SlotHasEffect(int bit0, int field, int c);

struct Ov002SelfF2 {
    unsigned short f_0;
    unsigned short b0 : 1;
    unsigned short field5 : 5;
    unsigned short _pad : 10;
};

int func_ov002_02204b2c(struct Ov002SelfF2 *self) {
    if (Ov002_CountActiveCards(0x135d) != 0) {
        return 0;
    }
    if (Ov002_LacksPlayerEffect1A1B(self->b0) == 0) {
        return 0;
    }
    return Ov002_SlotHasEffect(self->b0, self->field5, 0x152a) == 0 ? 1 : 0;
}
