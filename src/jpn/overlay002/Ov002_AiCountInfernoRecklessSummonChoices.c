#include "../game/ov002_ai.h"
#include "game/ov002_decision_cards.h"
#include "../game/ov002_ai_targets.h"
#include "../game/ov002_list_actions.h"
#include "../game/ov002_slot_stats.h"

int Ov002_AiCountInfernoRecklessSummonChoices(int player, int slotIndex) {
    return Ov002_CountListableCards(player, INFERNO_RECKLESS_SUMMON, Ov002_GetSlotCardId(player,
            slotIndex));
}
