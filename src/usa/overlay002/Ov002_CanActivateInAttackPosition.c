#include "../game/ov002_effect_steps.h"

extern char gOv002_Duel_BattlePosition[];

int Ov002_CanActivateInAttackPosition(Ov002Effect *effect) {
    unsigned short v = gOv002_Duel.players[effect->player & 1].slots[effect->slot].battlePosition;
    return v == 0;
}
