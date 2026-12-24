#include "../game/ov002_duel.h"

struct Ov002Arg { unsigned short _pad0; unsigned short bit0 : 1; };
extern int func_ov002_0228d84c(int a0, int a1);
extern int Ov002_CountMonsters(int a0);
extern int func_ov002_02280870(int a0);

int Ov002_AiUsesCreatureSwap(struct Ov002Arg *self) {
    int i;
    for (i = 0; i < 5; i++) {
        Ov002Slot *p = data_ov002_022cf08c.players[self->bit0 & 1].slots;
        if (p[i].card.id) {
            if (func_ov002_0228d84c(self->bit0, i) != 0)
                return 1;
        }
    }
    if (Ov002_CountMonsters(1 - self->bit0) == 1) {
        if (func_ov002_02280870(self->bit0) < 0)
            return 1;
    }
    return 0;
}
