#include "game/card_ids.h"
#include "../game/ov002_duel.h"
#include "../game/ov002_slot_stats.h"

extern int Card_IsEffectMonster(int id);

int Ov002_IsEffectMonsterInSlot(int player, int slot) {
    int id = gOv002_Duel.players[player & 1].slots[slot].card.id;

    switch (id) {
    case METAL_REFLECT_SLIME:
    case 0x172f:
    case STRONGHOLD_THE_MOVING_FORTRESS:
    case 0x1aca:
        return (gOv002_Duel.players[player & 1].slots[slot].flags >> 10) & 1;
    }
    return Card_IsEffectMonster(id);
}
