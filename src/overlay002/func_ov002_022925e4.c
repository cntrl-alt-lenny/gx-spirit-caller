#include "game/ov002_duel.h"

struct S { u16 a; u16 side : 1; u16 rest : 15; };

extern int func_ov002_021ca2b8(int a);
extern int func_ov002_021bd030(int a);
extern int func_0202e234(int a);
extern int func_0202e6f4(int a);

int func_ov002_022925e4(struct S *p)
{
    u32 i;
    u32 id;

    if (func_ov002_021ca2b8(p->side) == 0) {
        return 0;
    }
    if (func_ov002_021bd030(p->side) == 0) {
        return 0;
    }
    i = 0;
    if (i < data_ov002_022cf16c.players[p->side & 1].handCount) {
        do {
            id = data_ov002_022cf16c.players[p->side & 1].hand[i].id;
            if (func_0202e234(id) != 0 && func_0202e6f4(id) != 0) {
                return 1;
            }
            i++;
        } while (i < data_ov002_022cf16c.players[p->side & 1].handCount);
    }
    return 0;
}
