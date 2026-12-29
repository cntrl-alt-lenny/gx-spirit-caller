#include "../game/ov002_effect_steps.h"

extern char gOv002_Duel_SlotCounter[];

int Ov002_CanActivateWithSlotCounter(Ov002Effect *effect) {
    int v = (int)gOv002_Duel.players[effect->player & 1].slots[effect->slot].counter;

    return v != 0;
}
