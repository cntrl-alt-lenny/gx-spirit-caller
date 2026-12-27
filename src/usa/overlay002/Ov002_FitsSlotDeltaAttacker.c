#include "../game/ov002_duel.h"

extern int Ov002_GetSlotCardId(int player, int slot);
extern int Ov002_IsNormalMonsterInSlot(int arg0, int arg1);
extern int Ov002_SlotMatchesCardId(int a, int b, int c);
extern int Card_IsToken(int id);
struct Self { unsigned short f0; unsigned short side:1; };
int Ov002_FitsSlotDeltaAttacker(struct Self *self, int player, int idx) {

    int id = data_ov002_022cf08c.players[player & 1].slots[idx].card.id;
    int value = Ov002_GetSlotCardId(player, idx);
    int i;
    int count;
    if (id == 0) return 0;
    if (player != self->side) return 0;
    if (idx >= 5) return 0;
    if (data_ov002_022cf08c.players[player & 1].slots[idx].active == 0) return 0;
    if (Ov002_IsNormalMonsterInSlot(player, idx) == 0) return 0;
    if (Card_IsToken(id) != 0) return 0;
    count = 0;
    for (i = 0; i <= 4; i++) {
        if (data_ov002_022cf08c.players[player & 1].slots[i].active != 0) {
            if (Ov002_SlotMatchesCardId(player, i, value) != 0) count++;
        }
    }
    return count == 3;
}
