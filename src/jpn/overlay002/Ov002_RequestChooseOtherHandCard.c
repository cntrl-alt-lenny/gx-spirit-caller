#include "game/types.h"

extern void Ov002_StartPlayerRequest(int player, int kind, u16 first, u16 second);

void Ov002_RequestChooseOtherHandCard(int player, int effectId, int reveal) {
    Ov002_StartPlayerRequest(player, 6, (u16)effectId, (u16)reveal);
}
