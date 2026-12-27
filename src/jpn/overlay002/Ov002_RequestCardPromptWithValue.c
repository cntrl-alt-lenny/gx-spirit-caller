#include "game/types.h"

extern void Ov002_StartPlayerRequest(int player, int kind, u16 first, u16 second);

void Ov002_RequestCardPromptWithValue(int player, int effectId, int value) {
    Ov002_StartPlayerRequest(player, 18, (u16)effectId, (u16)value);
}
