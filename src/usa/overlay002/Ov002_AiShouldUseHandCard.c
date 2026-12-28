#include "../game/ov002_ai.h"
#include "game/ov002_decision_cards.h"

extern int Ov002_CountActiveCardsOf(int player, int id, int except);

/* With Slifer the Sky Dragon active, cards stay in the hand until there are more than six. */
int Ov002_AiShouldUseHandCard(int player) {
    if (DUEL.players[player & 1].handCount > 6) {
        return 1;
    }
    if (Ov002_CountActiveCardsOf(player, SLIFER_THE_SKY_DRAGON, -1) == 0) {
        return 1;
    }
    return 0;
}
