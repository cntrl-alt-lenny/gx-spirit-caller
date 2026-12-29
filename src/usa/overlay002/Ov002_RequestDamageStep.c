#include "../game/ov002_turn.h"
#include "../game/ov002_request.h"

void Ov002_RequestDamageStep(u32 markAttackUsed) {
    Ov002_StartPlayerRequest(DUEL.turnPlayer, 20, markAttackUsed & 0xffffu, 0);
}
