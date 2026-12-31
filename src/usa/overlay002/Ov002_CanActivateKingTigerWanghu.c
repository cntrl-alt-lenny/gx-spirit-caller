#include "../game/ov002_effect.h"
#include "../game/ov002_duel.h"
#include "../game/ov002_slot_stats.h"

int Ov002_CanActivateKingTigerWanghu(Ov002Effect *self) {
    int player = self->eventPlayer;
    int slot = self->eventSlot;
    if (gOv002_Duel.players[player & 1].slots[slot].card.id == 0) {
        return 0;
    }
    if (gOv002_Duel.players[player & 1].slots[slot].active == 0) {
        return 0;
    }
    return Ov002_GetSlotAttack(player, slot) <= 0x578;
}
