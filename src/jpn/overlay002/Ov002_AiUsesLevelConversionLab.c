#include "../game/ov002_duel.h"

typedef struct { unsigned short pad; unsigned short side : 1; } Self;

extern int Card_IsMonster(int x);
extern int Card_IsSpecialSummonOnly(int a);
extern int Ov002_CountFreeMonsterZones(int arg0);
extern int func_ov002_021c37e4(int side, int index);
int Ov002_AiUsesLevelConversionLab(Self *self) {
    unsigned int i;
    if (!((data_ov002_022cf08c.players[self->side & 1].slots[11].flags >> 17) & 1)) {
        if (Ov002_CountFreeMonsterZones(self->side) != 0) {
            i = 0;
            if (i < data_ov002_022cf08c.players[self->side & 1].handCount) do {
                unsigned int id = data_ov002_022cf08c.players[self->side & 1].hand[i].id;
                if (Card_IsMonster(id) != 0 && Card_IsSpecialSummonOnly(id) == 0) {
                    Ov002CardWord *p = &data_ov002_022cf08c.players[self->side & 1].hand[i];
                    if (func_ov002_021c37e4(self->side, p->index * 2 + p->player) >= 7) return 1;
                }
                i++;
            } while (i < data_ov002_022cf08c.players[self->side & 1].handCount);
        }
    }
    return 0;
}
