#include "../game/ov002_ai.h"
#include "game/ov002_decision_cards.h"

extern int Ov002_GetSlotCardId(int player, int slot);
extern int Ov002_CountListableCards(int player, int card, int filter);

int Ov002_AiCountInfernoRecklessSummonChoices(int player, int slotIndex) {
    return Ov002_CountListableCards(player, INFERNO_RECKLESS_SUMMON, Ov002_GetSlotCardId(player,
            slotIndex));
}
