#include "../game/ov002_duel.h"

struct Self { unsigned short f0; unsigned short b0 : 1; unsigned short mid : 14; unsigned short b15 : 1; };

extern int func_ov002_022575f0(int arg0);
extern int func_ov002_0228c754(int arg0, unsigned int mask, int (*callback)(int, int));
extern int Ov002_GetSlotBaseAttack(int a, int b);
extern int func_ov002_0228da7c(int player, int idx);

int Ov002_AiRepliesWithEdgeHammer(struct Self *self) {
    int mask;
    int result;
    self->b15 = 1;
    mask = func_ov002_022575f0((int)self);
    result = func_ov002_0228c754(1 - self->b0, mask, func_ov002_0228da7c);
    self->b15 = 0;
    if (result >= 0) {
        int value = Ov002_GetSlotBaseAttack(1 - self->b0, result);
        if (data_ov002_022cf08c.players[(1 - self->b0) & 1].lifePoints <= value)
            return 1;
    }
    return 0;
}
