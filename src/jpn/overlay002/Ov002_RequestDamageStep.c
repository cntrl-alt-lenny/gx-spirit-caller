#include "../game/ov002_turn.h"

extern void Ov002_StartPlayerRequest(int player, int kind, u16 first, u16 second);

void Ov002_RequestDamageStep(u32 markAttackUsed) {
    Ov002_StartPlayerRequest(DUEL.turnPlayer, 20, markAttackUsed & 0xffffu, 0);
}
