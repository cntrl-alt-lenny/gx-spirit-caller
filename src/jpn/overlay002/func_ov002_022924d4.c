#include "../game/ov002_duel.h"

struct S { u16 a; u16 side : 1; u16 rest : 15; };

extern int func_ov002_021ca1d8(int a);
extern int func_ov002_021bcf50(int a);
extern int func_0202e1e0(int a);
extern int func_0202e6a0(int a);

int func_ov002_022924d4(struct S *p)
{
    u32 i;
    u32 id;

    if (func_ov002_021ca1d8(p->side) == 0) {
        return 0;
    }
    if (func_ov002_021bcf50(p->side) == 0) {
        return 0;
    }
    i = 0;
    if (i < data_ov002_022cf08c.players[p->side & 1].handCount) {
        do {
            id = data_ov002_022cf08c.players[p->side & 1].hand[i].id;
            if (func_0202e1e0(id) != 0 && func_0202e6a0(id) != 0) {
                return 1;
            }
            i++;
        } while (i < data_ov002_022cf08c.players[p->side & 1].handCount);
    }
    return 0;
}
