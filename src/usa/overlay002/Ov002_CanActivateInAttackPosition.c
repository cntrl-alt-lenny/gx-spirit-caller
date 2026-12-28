#include "../game/ov002_effect_steps.h"

extern char gOv002_Duel_BattlePosition[];

int Ov002_CanActivateInAttackPosition(Ov002Effect *effect) {
    unsigned short v = *(unsigned short *)(gOv002_Duel_BattlePosition + (effect->player & 1) *
            (int)sizeof(Ov002Player) +
            effect->slot * (int)sizeof(Ov002Slot));
    return v == 0;
}
