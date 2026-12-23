/* func_ov002_02273ad4: bit1 of data_ov002_022cd300+0x16 short-circuits to 1;
 * else dispatch func_0202b878 on a 15-bit field of field_0 and branch on
 * whether it's 9. */
#include "game/ov002_selection.h"

extern int func_0202b878(int id);
extern int func_ov002_02272a24(void);
extern int func_ov002_02271ab4(void);

int func_ov002_02273ad4(void) {
    unsigned int bit1 = data_ov002_022cd300.flag1;
    if (bit1) return 1;
    unsigned int field = data_ov002_022cd300.card;
    if (func_0202b878(field) == 9) return func_ov002_02272a24();
    return func_ov002_02271ab4();
}
