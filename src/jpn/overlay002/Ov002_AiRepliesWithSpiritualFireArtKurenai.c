#include "../game/ov002_duel.h"

struct Self { unsigned short f0; unsigned short b0 : 1; unsigned short rest : 15; };

extern int func_ov002_022575f0(int arg0);
extern int func_ov002_0228c754(int arg0, unsigned int mask, int (*callback)(int, int));
extern int Ov002_GetSlotBaseAttack(int a, int b);
extern int func_ov002_0228da7c(int player, int idx);

int Ov002_AiRepliesWithSpiritualFireArtKurenai(struct Self *self) {
    int mask = func_ov002_022575f0((int)self);
    int result = func_ov002_0228c754(self->b0, mask, func_ov002_0228da7c);
    if (result >= 0) {
        int value = Ov002_GetSlotBaseAttack(self->b0, result);
        if (data_ov002_022cf08c.players[(1 - self->b0) & 1].lifePoints <= value)
            return 1;
    }
    return 0;
}
