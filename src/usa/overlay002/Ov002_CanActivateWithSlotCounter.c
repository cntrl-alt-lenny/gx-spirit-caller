#include "../game/ov002_effect_steps.h"

extern char gOv002_Duel_SlotCounter[];

int Ov002_CanActivateWithSlotCounter(Ov002Effect *effect) {
    int v = *(int *)(gOv002_Duel_SlotCounter + (effect->player & 1) * (int)sizeof(Ov002Player) +
            effect->slot * (int)sizeof(Ov002Slot));

    return v != 0;
}
