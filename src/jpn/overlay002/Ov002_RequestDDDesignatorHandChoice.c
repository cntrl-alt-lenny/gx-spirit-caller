#include "game/types.h"
#include "../game/ov002_request.h"

void Ov002_RequestDDDesignatorHandChoice(int player, int effectId, int declaredId) {
    Ov002_StartPlayerRequest(player, 7, (u16)effectId, (u16)declaredId);
}
