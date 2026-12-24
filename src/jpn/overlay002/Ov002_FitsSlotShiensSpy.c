#include "../game/ov002_duel.h"

typedef struct {
    unsigned short id;
    unsigned short flag : 1;
    unsigned short rest : 15;
} Card;

extern char data_ov002_022ce1a8[];

extern int Ov002_CanChangeControl(int player, int idx, int id);
extern int func_ov002_021c1d64(void *self, int player, int idx);
extern int func_ov002_021c1e10(void *self, int player, int idx);

int Ov002_FitsSlotShiensSpy(Card *self, int player, int idx) {
    if (self->flag != player)
        return 0;
    if (idx >= 5)
        return 0;
    if (data_ov002_022cf08c.players[player & 1].slots[idx].card.id == 0)
        return 0;
    if (func_ov002_021c1e10(self, player, idx) == 0)
        return 0;
    if (Ov002_CanChangeControl(player, idx, self->id) == 0)
        return 0;
    if (func_ov002_021c1d64(self, player, idx) != 0)
        return 0;
    if (*(int *)(data_ov002_022ce1a8 + 0x5c0) == 0) {
        if (data_ov002_022cf08c.players[player & 1].slots[idx].active == 0)
            return 0;
    }
    return 1;
}
