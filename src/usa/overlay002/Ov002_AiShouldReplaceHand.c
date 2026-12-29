#include "../game/ov002_ai.h"
#include "../game/ov002_ai_targets.h"
#include "../game/ov002_prediction.h"

/* When the boards compare as AI_BEHIND or AI_FACING_2000_ATK, with at least four cards in hand and
 * none of them worth keeping. */
int Ov002_AiShouldReplaceHand(Ov002Effect *effect) {
    u32 i;

    if (Ov002_AiCompareBoards(effect->player) >= AI_EVEN) {
        return 0;
    }
    if (DUEL.players[effect->player & 1].handCount <= 3) {
        return 0;
    }
    for (i = 0; i < DUEL.players[effect->player & 1].handCount; i++) {
        u32 id = DUEL.players[effect->player & 1].hand[i].id;

        if (Ov002_AiShouldKeepCard(effect->player, 1, (u16)id) != 0) {
            return 0;
        }
        if (Ov002_AiIsPriorityCard(id, 0) != 0) {
            return 0;
        }
    }
    return 1;
}
