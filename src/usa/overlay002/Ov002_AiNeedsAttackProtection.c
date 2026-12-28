#include "../game/ov002_ai.h"
#include "game/ov002_decision_cards.h"

extern int Ov002_CountSlotMatches(int player, int cardId);
extern int Ov002_AiCompareBoards(int player);

int Ov002_AiNeedsAttackProtection(Ov002Effect *effect) {
    int steelcage, concealingLight, revealingLight, messenger;
    int protectionCount;

    concealingLight = Ov002_CountSlotMatches(effect->player, SWORDS_OF_CONCEALING_LIGHT);
    steelcage = Ov002_CountSlotMatches(effect->player, NIGHTMARE_S_STEELCAGE);
    revealingLight = Ov002_CountSlotMatches(effect->player, SWORDS_OF_REVEALING_LIGHT);
    messenger = Ov002_CountSlotMatches(effect->player, MESSENGER_OF_PEACE);
    protectionCount = concealingLight + (steelcage + (revealingLight + messenger));
    protectionCount -= (effect->slot <= FIELD_SLOT);
    if (protectionCount > 0) {
        return 0;
    }
    return Ov002_AiCompareBoards(effect->player) < 0;
}
