#include "../game/ov002_duel.h"

struct Self { char pad[2]; u16 player:1; };

extern int Ov002_CountFittingSlotsOf(int a, int b);
extern int Ov002_IsEquipCardAt(int player, int idx, int id);
int Ov002_AiRepliesWithCollectedPower(struct Self *self) {
    int i;
    if (Ov002_CountFittingSlotsOf((int)self, self->player) == 0) return 0;
    for (i = 5; i < 10; i++) {
        int player = 1 - self->player;
        if (data_ov002_022cf08c.players[player & 1].slots[i].card.id != 0 && data_ov002_022cf08c.players[player & 1].slots[i].active != 0) {
            if (Ov002_IsEquipCardAt(player, i, data_ov002_022cf08c.players[player & 1].slots[i].card.id) != 0) return 1;
        }
    }
    return 0;
}
