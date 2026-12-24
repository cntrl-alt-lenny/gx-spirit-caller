#include "../game/ov002_duel.h"

struct Self { u16 f0; u16 bit0 : 1; u16 rest : 15; };

extern int func_ov002_022575f0(int arg0);
extern int func_ov002_0228c754(int arg0, unsigned int mask, int (*callback)(int, int));
extern int Ov002_GetSlotBaseAttack(int a, int b);
extern int func_ov002_0228da7c(int player, int idx);
int func_ov002_02294f1c(struct Self *self) {
    int mask = func_ov002_022575f0((int)self);
    int index = func_ov002_0228c754(self->bit0, mask, func_ov002_0228da7c);
    if (index >= 0) {
        int value = Ov002_GetSlotBaseAttack(self->bit0, index);
        if (data_ov002_022cf08c.players[(1 - self->bit0) & 1].lifePoints <= value / 2) return 1;
    }
    return 0;
}
