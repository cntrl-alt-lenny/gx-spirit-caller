#include "../game/ov002_player_fields.h"
#include "../game/ov002_effect_steps.h"

int Ov002_CanActivateWithSlotCounter(Ov002Effect *effect) {
    int v = (int)gOv002_Duel.players[effect->player & 1].slots[effect->slot].counter;

    return v != 0;
}
