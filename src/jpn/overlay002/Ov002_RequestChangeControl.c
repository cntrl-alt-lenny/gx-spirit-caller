#include "game/types.h"

extern void Ov002_StartPlayerRequest(int player, int kind, u16 first, u16 second);

void Ov002_RequestChangeControl(int player, int slot) {
    Ov002_StartPlayerRequest(1 - player, 11, slot, 0);
}
