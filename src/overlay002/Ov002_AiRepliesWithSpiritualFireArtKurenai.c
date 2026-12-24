#include "game/ov002_duel.h"

struct Self { unsigned short f0; unsigned short b0 : 1; unsigned short rest : 15; };

extern int func_ov002_022576d8(int arg0);
extern int func_ov002_0228c864(int arg0, unsigned int mask, int (*callback)(int, int));
extern int Ov002_GetSlotBaseAttack(int a, int b);
extern int func_ov002_0228db8c(int player, int idx);

int Ov002_AiRepliesWithSpiritualFireArtKurenai(struct Self *self) {
    int mask = func_ov002_022576d8((int)self);
    int result = func_ov002_0228c864(self->b0, mask, func_ov002_0228db8c);
    if (result >= 0) {
        int value = Ov002_GetSlotBaseAttack(self->b0, result);
        if (data_ov002_022cf16c.players[(1 - self->b0) & 1].lifePoints <= value)
            return 1;
    }
    return 0;
}
