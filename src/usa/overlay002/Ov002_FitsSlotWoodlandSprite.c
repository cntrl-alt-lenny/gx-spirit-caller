#include "../game/ov002_duel.h"

typedef struct {
    char pad0[2];
    unsigned short bit0 : 1;
    unsigned short field1_5 : 5;
    unsigned short pad6 : 10;
} S021ec110;

extern int func_ov002_021b32d0(int, int, int, int);
extern int func_ov002_021c22cc(int, int);

int Ov002_FitsSlotWoodlandSprite(S021ec110 *p, int arg1, int arg2) {
    if (arg2 < 5) {
        return 0;
    }
    if (data_ov002_022cf08c.players[arg1 & 1].slots[arg2].card.id == 0) {
        return 0;
    }
    if (func_ov002_021b32d0(arg1, arg2, p->bit0, p->field1_5) == 0) {
        return 0;
    }
    return func_ov002_021c22cc(arg1, arg2) != 0;
}
