#include "../game/ov002_ai.h"
#include "game/ov002_decision_cards.h"

extern int Ov002_CountActiveCardsOf(unsigned int player, int id, int except);

int Ov002_AiRepliesWithMysticalSpaceTyphoon(Ov002Effect *effect) {
    if (Ov002_CountActiveCardsOf(effect->player, MIRAGE_OF_NIGHTMARE, -1) != 0) {
        if (DUEL.turnPlayer != effect->player) {
            if (DUEL.phase == 5) {
                return 1;
            }
        }
        if (DUEL.turnPlayer == effect->player) {
            if (DUEL.phase <= 1) {
                return 1;
            }
        }
    }
    return 0;
}
