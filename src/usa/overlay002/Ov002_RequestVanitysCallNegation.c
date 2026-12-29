#include "game/types.h"
#include "../game/ov002_request.h"

void Ov002_RequestVanitysCallNegation(int player, int linkCount) {
    Ov002_StartPlayerRequest(player, 12, (u16)linkCount, 0);
}
