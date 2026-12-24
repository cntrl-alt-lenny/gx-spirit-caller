#include "../game/ov002_duel.h"

struct Self {
    char pad[0x14];
    unsigned int low : 9;
    unsigned int player : 1;
    unsigned int slot : 4;
    unsigned int rest : 18;
};

extern int Ov002_GetSlotAttack(int a, int b);

int Ov002_CanActivateKingTigerWanghu(struct Self *self) {
    int player = self->player;
    int slot = self->slot;
    if (data_ov002_022cf08c.players[player & 1].slots[slot].card.id == 0)
        return 0;
    if (data_ov002_022cf08c.players[player & 1].slots[slot].active == 0)
        return 0;
    return Ov002_GetSlotAttack(player, slot) <= 0x578;
}
