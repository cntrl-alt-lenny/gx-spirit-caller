#include "game/types.h"

extern void Ov002_StartPlayerRequest(int player, int kind, u16 first, u16 second);

void Ov002_RequestChooseHandCard(int player, int effectId) {
    Ov002_StartPlayerRequest(player, 7, (u16)effectId, 0);
}
