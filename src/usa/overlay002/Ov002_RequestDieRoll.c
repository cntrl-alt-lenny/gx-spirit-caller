#include "game/types.h"
#include "../game/ov002_request.h"

void Ov002_RequestDieRoll(int player, int slot) {
    Ov002_StartPlayerRequest(player, 22, (u16)slot, 0);
}
