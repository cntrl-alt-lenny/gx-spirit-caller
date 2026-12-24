#include "../game/ov002_duel.h"

typedef struct { unsigned short pad; unsigned short side:1; } Self;

extern int Card_IsMonster(int x);
extern int Card_IsSpecialSummonOnly(int a);
extern int func_ov002_021c37e4(int side, int index);
int func_ov002_022967f0(Self *self) {
    unsigned i;
    if ((data_ov002_022cf08c.players[self->side & 1].slots[11].flags >> 17) & 1)
        return 0;
    i = 0;
    if (i < data_ov002_022cf08c.players[self->side & 1].handCount) {
        do {
            int id = data_ov002_022cf08c.players[self->side & 1].hand[i].id;
            if (Card_IsMonster(id) != 0 && Card_IsSpecialSummonOnly(id) == 0) {
                Ov002CardWord *slot = &data_ov002_022cf08c.players[self->side & 1].hand[i];
                if (func_ov002_021c37e4(self->side, slot->index * 2 + slot->player) >= 5)
                    return 1;
            }
            i++;
        } while (i < data_ov002_022cf08c.players[self->side & 1].handCount);
    }
    return 0;
}
