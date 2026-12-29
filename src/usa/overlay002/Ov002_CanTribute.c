#include "../game/ov002_field.h"
#include "game/ov002_effect_cards.h"
#include "game/card_ids.h"
#include "../game/ov002_battle.h"
#include "../game/ov002_field_counts.h"
#include "../game/ov002_slot_effects.h"
#include "../game/ov002_slot_stats.h"
#include "../game/ov002_summon_rules.h"

/* Whether tributingPlayer may tribute the monster in player's slot. An opposing monster needs
 * the Soul Exchange effect with tributingPlayer as its value. */
int Ov002_CanTribute(int tributingPlayer, int player, int slot) {
    int id = Ov002_GetSlotCardId(player, slot);
    if (id == 0) {
        return 0;
    }
    if (slot >= MONSTER_SLOTS) {
        return 0;
    }
    if (Ov002_CountActiveCards(MASK_OF_RESTRICT) > 0) {
        return 0;
    }
    if (tributingPlayer != player) {
        if (Ov002_SlotHasEffectValue(player, slot, SOUL_EXCHANGE, tributingPlayer) == 0) {
            return 0;
        }
    }
    if (Ov002_SlotHasEffect(player, slot, ARCHFIEND_S_ROAR) != 0) {
        return 0;
    }
    if (Ov002_SlotHasEffect(player, slot, MIND_CONTROL) != 0) {
        return 0;
    }
    /* These two cards cannot be tributed while their effect is on. */
    if (id == 0x1900 || id == 0x1aad) {
        u32 flags = gOv002_Duel.players[player & 1].slots[slot].flags;
        u16 faceUp = gOv002_Duel.players[player & 1].slots[slot].faceUp;
        if (EFFECT_ACTIVE(faceUp, flags)) {
            return 0;
        }
    }
    return 1;
}
