#include "game/ov002_effect_steps.h"
#include "game/card_text.h"
#include "game/ov002_counters.h"
#include "game/ov002_target_slot.h"

extern int Card_GetSpellCounterLimit(int card);

int Ov002_FitsSlotSpellCounterTarget(Ov002Effect *effect, int player, int slot) {
    int cardId = Ov002_GetSlotCardId(player, slot);
    Ov002CardWord *row;
    int counters, limit;

    if (cardId == 0) {
        return 0;
    }
    if (SLOT(player, slot).faceUp == 0) {
        return 0;
    }
    row = &SLOT(player, slot).card;
    if (COPY_AT(row) == effect->copy) {
        return 0;
    }
    if (Ov002_CanTargetSlot(effect, player, slot) == 0) {
        return 0;
    }
    if (Card_IsMonster(cardId)) {
        if (slot >= MONSTER_SLOTS) {
            return 0;
        }
    }
    if (!Card_IsMonster(cardId)) {
        if (slot < FIRST_BACK_ROW) {
            return 0;
        }
    }
    if ((SLOT(player, slot).flags >> SLOT_EFFECTS_DISABLED_BIT) & 1) {
        return 0;
    }
    counters = Ov002_GetSlotSpellCounterCount(player, slot);
    limit = Card_GetSpellCounterLimit(cardId);
    return counters < limit ? 1 : 0;
}
