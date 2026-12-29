#include "../game/ov002_ai_targets.h"

int Ov002_AiFindFallbackTribute(int player, int forSummon) {
    unsigned int mask = Ov002_AiGetTributeMask(player, forSummon);

    return Ov002_AiPickFallbackTributeFromMask(player, forSummon, mask);
}
