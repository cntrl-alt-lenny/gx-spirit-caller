#include "../game/ov002_ai.h"
#include "game/ov002_decision_cards.h"

extern int Ov002_CountActiveCardsOf(int player, int id, int except);
extern int Ov002_AiShouldKeepCard(int player, int priority, int id);
extern int Ov002_AiPrefersDiscard(int id, int mode, int includeOptional);

int Ov002_AiUsesCardDestruction(Ov002Effect *effect) {
    u32 i;
    int count = 0;
    u32 id;

    if (DUEL.players[(1 - effect->player) & 1].handCount < 3) {
        return 0;
    }
    if (Ov002_CountActiveCardsOf(effect->player, MAGICAL_THORN, -1) != 0) {
        return 1;
    }
    i = 0;
    if (i < DUEL.players[effect->player & 1].handCount) {
        do {
            id = DUEL.players[effect->player & 1].hand[i].id;
            if (Ov002_AiShouldKeepCard(effect->player, 1, (u16)id) != 0) {
                return 0;
            }
            if (Ov002_AiPrefersDiscard(id, 0, 0) != 0) {
                count++;
            }
            i++;
        } while (i < DUEL.players[effect->player & 1].handCount);
    }
    if (DUEL.players[(1 - effect->player) & 1].handCount >= 5) {
        return 1;
    }
    return count > 0;
}
