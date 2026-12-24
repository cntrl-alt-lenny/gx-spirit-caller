#include "../game/ov002_duel.h"

struct Obj {
    char pad0[2];
    unsigned short player : 1;
    unsigned short rest : 15;
};

int Ov002_FitsSlotMindHaxorz(struct Obj *obj, unsigned int player, unsigned int kind)
{
    Ov002CardWord *slot;

    slot = &data_ov002_022cf08c.players[player & 1].slots[kind].card;
    if (slot->id == 0) {
        return 0;
    }
    if (obj->player == player) {
        return 0;
    }
    return data_ov002_022cf08c.players[player & 1].slots[kind].active == 0;
}
