#include "../game/ov002_duel.h"

typedef struct {
    u16 id;
    u16 side : 1;
    u16 rest : 15;
} Card;

extern int func_ov002_021ff2cc(Card *c, int b);
extern int func_ov002_021bbe70(int a);
extern int func_ov002_021ff230(Card *c, int b);
extern int func_ov002_02253600(int a, int b, int c);

int func_ov002_02204d30(Card *c, int b)
{
    u32 i;

    if (func_ov002_021ff2cc(c, b) == 0) {
        return 0;
    }
    if (func_ov002_021bbe70(c->side) != 0) {
        return 0;
    }
    if (func_ov002_021ff230(c, b) == 0) {
        return 0;
    }
    i = 0;
    if (i < data_ov002_022cf08c.players[c->side & 1].handCount) {
        do {
            if (func_ov002_02253600(c->side, c->id, i) != 0) {
                return 1;
            }
            i++;
        } while (i < data_ov002_022cf08c.players[c->side & 1].handCount);
    }
    return 0;
}
