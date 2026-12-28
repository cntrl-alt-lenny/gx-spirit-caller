#include "../game/ov002_duel.h"

extern int Card_IsEffectMonster(int id);

int Ov002_IsEffectMonsterInSlot(int player, int slot) {
    int id = gOv002_Duel.players[player & 1].slots[slot].card.id;

    switch (id) {
    case 0x1636:
    case 0x172f:
    case 0x1809:
    case 0x1aca:
        return (gOv002_Duel.players[player & 1].slots[slot].flags >> 10) & 1;
    }
    return Card_IsEffectMonster(id);
}
