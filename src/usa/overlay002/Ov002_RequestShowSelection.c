#include "game/types.h"

extern void Ov002_StartPlayerRequest(int player, int kind, u16 first, u16 second);

void Ov002_RequestShowSelection(int player, int effectId, int selection) {
    Ov002_StartPlayerRequest(player, 19, (u16)effectId, (u16)selection);
}
