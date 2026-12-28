#include "../game/ov002_effect_steps.h"

extern char gOv002_Duel_BattlePosition[];

int Ov002_CanActivateInDefencePosition(Ov002Effect *effect) {
    unsigned short battlePosition = *(unsigned short *)(gOv002_Duel_BattlePosition + (effect->player & 1) *
            (int)sizeof(Ov002Player) +
            effect->slot * (int)sizeof(Ov002Slot));
    return battlePosition != 0;
}
