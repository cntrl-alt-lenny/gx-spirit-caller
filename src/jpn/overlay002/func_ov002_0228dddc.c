/* func_ov002_0228dddc: look up ((row+0x120) as Ov002Slot[])[b].id, then
 * combine Card_GetDeckLimit(id) and func_ov002_02281494(id, 0) into
 * (3 - r1) + r2. */
#include "ov002_core.h"
extern int Card_GetDeckLimit(int id);
extern int func_ov002_02281494(int id, int b);

int func_ov002_0228dddc(int a, int b) {
    char *row = data_ov002_022cf08c + (a & 1) * 0x868;
    struct Ov002Slot *table = (struct Ov002Slot *)(row + 0x120);
    int id = table[b].id;
    int r1 = Card_GetDeckLimit(id);
    int r2 = func_ov002_02281494(id, 0);
    return (3 - r1) + r2;
}
