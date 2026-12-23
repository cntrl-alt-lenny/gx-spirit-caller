/* func_ov002_022739e4: bit1 of data_ov002_022cd220+0x16 short-circuits to 1;
 * else dispatch func_0202b824 on a 15-bit field of field_0 and branch on
 * whether it's 9. */
#include "../game/ov002_selection.h"

extern int func_0202b824(int id);
extern int func_ov002_02272934(void);
extern int func_ov002_022719c4(void);

int func_ov002_022739e4(void) {
    unsigned int bit1 = data_ov002_022cd220.flag1;
    if (bit1) return 1;
    unsigned int field = data_ov002_022cd220.card;
    if (func_0202b824(field) == 9) return func_ov002_02272934();
    return func_ov002_022719c4();
}
