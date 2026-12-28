#include "../game/ov002_ai.h"

extern int Ov002_AiCompareBoards(int player);
extern int Ov002_AiShouldKeepCard(int player, int priority, int id);
extern int Ov002_AiIsPriorityCard(int id, int excludeConditional);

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
