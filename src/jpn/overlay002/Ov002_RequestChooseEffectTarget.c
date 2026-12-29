#include "game/types.h"
#include "../game/ov002_request.h"

void Ov002_RequestChooseEffectTarget(int player, int effectId, int value) {
    Ov002_StartPlayerRequest(player, 10, (u16)effectId, (u16)value);
}
