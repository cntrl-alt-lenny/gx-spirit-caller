#include "../game/ov002_duel.h"

extern int Card_IsEffectMonster(int id);

int func_ov002_021b8f20(int player, int slot) {
    int id = data_ov002_022cf08c.players[player & 1].slots[slot].card.id;

    switch (id) {
    case 0x1636:
    case 0x172f:
    case 0x1809:
    case 0x1aca:
        return (data_ov002_022cf08c.players[player & 1].slots[slot].flags >> 10) & 1;
    }
    return Card_IsEffectMonster(id);
}
