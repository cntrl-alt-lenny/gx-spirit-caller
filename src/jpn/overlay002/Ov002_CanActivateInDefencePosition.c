#include "../game/ov002_player_fields.h"
#include "../game/ov002_effect_steps.h"

int Ov002_CanActivateInDefencePosition(Ov002Effect *effect) {
    unsigned short battlePosition = SLOT(effect->player, effect->slot).battlePosition;
    return battlePosition != 0;
}
