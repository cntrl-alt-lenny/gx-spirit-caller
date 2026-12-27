#include "game/types.h"

extern void Ov002_StartPlayerRequest(int player, int kind, u16 first, u16 second);

void Ov002_RequestGraveCardChoice(int player, int effectId, int filter) {
    Ov002_StartPlayerRequest(player, 17, (u16)effectId, (u16)filter);
}
