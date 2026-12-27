#include "../game/ov002_ai.h"
#include "game/ov002_decision_cards.h"

extern int Ov002_CountActiveCardsOf(int player, int id, int except);
extern int Ov002_AiCompareBoards(int player);
extern int Ov002_AiAcceptsFieldDuplicate(Ov002Effect *effect, Ov002Effect *previous);

int Ov002_AiUsesLevelLimitAreaB(Ov002Effect *effect, Ov002Effect *previous) {
    if (Ov002_CountActiveCardsOf(effect->player, GRAVITY_BIND, -1) != 0) {
        return 0;
    }
    if (Ov002_AiCompareBoards(effect->player) > 0) {
        return 0;
    }
    return Ov002_AiAcceptsFieldDuplicate(effect, previous);
}
