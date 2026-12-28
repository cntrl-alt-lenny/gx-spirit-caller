#include "../game/ov002_ai.h"
#include "../game/ov002_turn.h"

extern int Ov002_CountInHandByType(int player, int type);

int Ov002_AiRepliesWithBubbleIllusion(Ov002Effect *effect) {
    if (TURN.turnPlayer != 1 - effect->player) {
        return 0;
    }
    if ((u32)TURN.phase >= BATTLE_PHASE) {
        return 0;
    }
    return Ov002_CountInHandByType(effect->player, CARD_TYPE_TRAP) != 0;
}
