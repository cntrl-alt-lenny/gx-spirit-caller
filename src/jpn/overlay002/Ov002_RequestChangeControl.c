#include "game/types.h"
#include "../game/ov002_request.h"

void Ov002_RequestChangeControl(int player, int slot) {
    Ov002_StartPlayerRequest(1 - player, 11, slot, 0);
}
