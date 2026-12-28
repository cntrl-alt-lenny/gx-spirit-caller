#include "../game/ov002_ai.h"
#include "game/ov002_decision_cards.h"

extern int Ov002_CountSlotMatches(int player, int cardId);
extern int Ov002_CountMonsters(int player);
extern int Ov002_CountInHand(int player, int cardId);
extern int Ov002_AiCompareBoards(int player);

int Ov002_AiUsesMindControl(Ov002Effect *effect) {
    if (Ov002_CountSlotMatches(effect->player, ALTAR_FOR_TRIBUTE) != 0) {
        return 1;
    }
    if (Ov002_CountMonsters(effect->player) != 0) {
        if (Ov002_CountInHand(effect->player, GIFT_OF_THE_MARTYR) != 0) {
            return 1;
        }
        if (Ov002_AiCompareBoards(effect->player) > 0) {
            return 1;
        }
    }
    return 0;
}
