#include "../game/ov002_duel.h"

typedef struct { unsigned short id; unsigned short side : 1; } Card;

extern int Ov002_CanStillEnterBattlePhase(int x);
extern int Ov002_GetSlotAttack(int a, int b);
extern int Ov002_EffectFitsSlot(int a0, int a1, int a2);
extern void Ov002_ComputeCardStats(int a, int b, int *out);
int func_ov002_02293b18(Card *self) {
    int out[11];
    int limit = 0;
    int i;
    if (Ov002_CanStillEnterBattlePhase(self->side) == 0) return 0;
    for (i = 0; i < 5; i++) {
        if (data_ov002_022cf08c.players[self->side & 1].slots[i].card.id != 0 && data_ov002_022cf08c.players[self->side & 1].slots[i].value == 0) {
            limit = limit > Ov002_GetSlotAttack(self->side, i) ? limit : Ov002_GetSlotAttack(self->side, i);
        }
    }
    for (i = 0; i < 5; i++) {
        if (Ov002_EffectFitsSlot((int)self, 1 - self->side, i) != 0) {
            Ov002_ComputeCardStats(1 - self->side, i, out);
            if (data_ov002_022cf08c.players[(1 - self->side) & 1].slots[i].value == 0) {
                if (out[5] >= limit && out[6] < limit) return 1;
            } else {
                if (out[6] >= limit && out[5] < limit) return 1;
            }
        }
    }
    return 0;
}
