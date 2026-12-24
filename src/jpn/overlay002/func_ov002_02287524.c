#include "../game/ov002_duel.h"

struct Self { u16 f0; u16 bit0:1; u16 rest:15; };

extern int Card_IsEffectMonster(int unused0);
extern int Card_GetFlipKind(int id);
int func_ov002_02287524(struct Self *self) {
    int i, j;
    int count = 0;
    for (i = 0; i < 2; i++) {
        Ov002Slot *p = data_ov002_022cf08c.players[i & 1].slots;
        for (j = 0; j < 5; j++, p++) {
            if (p->card.id != 0) {
                if (Card_IsEffectMonster(p->card.id) != 0) count++;
            }
        }
    }
    if (data_ov002_022cf08c.players[(1 - self->bit0) & 1].lifePoints <= count * 500) return 1;
    { count = 0;
    for (j = 0; j < 5; j++) {
        if (data_ov002_022cf08c.players[(1 - self->bit0) & 1].slots[j].card.id != 0 && data_ov002_022cf08c.players[(1 - self->bit0) & 1].slots[j].active == 0) count++;
        {
        if (data_ov002_022cf08c.players[self->bit0 & 1].slots[j].card.id != 0 && data_ov002_022cf08c.players[self->bit0 & 1].slots[j].active == 0) {
            if (Card_GetFlipKind(data_ov002_022cf08c.players[self->bit0 & 1].slots[j].card.id) != 0) return 0;
        }
    }
    } if (count <= 0) return 0; return 1; }
}
