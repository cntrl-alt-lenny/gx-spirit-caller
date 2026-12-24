#include "../game/ov002_duel.h"

struct Self { u16 val; u16 side:1; u16 rest:15; char pad[8]; u16 result; };

extern int Card_GetAttackOrUnknown(int unused0);
extern int Card_IsMonster(int x);
extern int Ov002_GoesToGrave(int arg0);
extern int Ov002_EffectFitsSlot(int a0, int a1, int a2);
int func_ov002_02208bb8(struct Self *self) {
    u32 i;
    int best = -1;
    int id, value;
    int j;
    i = 0;
    if (i < data_ov002_022cf08c.players[self->side & 1].handCount) {
        do {
            id = data_ov002_022cf08c.players[self->side & 1].hand[i].id;
            value = Card_GetAttackOrUnknown(id);
            if (Card_IsMonster(id) != 0 && best < value && value != 0xffff) {
                if (Ov002_GoesToGrave(data_ov002_022cf08c.players[self->side & 1].hand[i].index * 2 + data_ov002_022cf08c.players[self->side & 1].hand[i].player) != 0) best = value;
            }
            i++;
        } while (i < data_ov002_022cf08c.players[self->side & 1].handCount);
    }
    if (best < 0) return 0;
    self->result = best;
    for (j = 0; j <= 4; j++) {
        if (Ov002_EffectFitsSlot((int)self, 1 - self->side, j) != 0) return 2;
    }
    return 0;
}
