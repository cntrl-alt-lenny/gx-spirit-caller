#include "../game/ov002_effect_steps.h"

extern char gOv002_Duel_BattlePosition[];

int Ov002_CanActivateInDefencePosition(Ov002Effect *effect) {
    unsigned short battlePosition = SLOT(effect->player, effect->slot).battlePosition;
    return battlePosition != 0;
}
