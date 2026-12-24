/* func_ov002_02288214: 1 iff the slot referenced by arg0+20 scores >= 1200
 * (Card_GetAttack of its id). */
#include "ov002_core.h"
extern char data_ov002_022d0250[];
extern int Card_GetAttack(int id);
struct SlotU16b { u16 id : 13; };
int func_ov002_02288214(void *arg0) {
    int idx = (unsigned)(*(int *)((char *)arg0 + 20) << 23) >> 21;
    return Card_GetAttack(((struct SlotU16b *)(data_ov002_022d0250 + idx))->id) >= 1200;
}
