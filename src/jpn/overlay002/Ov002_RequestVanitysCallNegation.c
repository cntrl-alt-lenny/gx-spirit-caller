#include "game/types.h"

extern void Ov002_StartPlayerRequest(int player, int kind, u16 first, u16 second);

void Ov002_RequestVanitysCallNegation(int player, int linkCount) {
    Ov002_StartPlayerRequest(player, 12, (u16)linkCount, 0);
}
