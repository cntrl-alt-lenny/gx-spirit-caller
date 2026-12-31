#include "../game/ov002_battle.h"
#include "../game/ov002_turn.h"
#include "game/ov002_decision_cards.h"
#include "../game/ov002_counters.h"
#include "../game/ov002_field_counts.h"
#include "../game/ov002_slot_effects.h"
#include "../game/ov002_slot_stats.h"
#include "../game/ov002_summon.h"

enum { TYPE_DRAGON = 1 };

/* For an occupied slot, a refusal also records the reason for the local player. */
int Ov002_CanChangeBattlePosition(int player, int slot) {
    int spellImmunity, trapImmunity;

    if (SLOT(player, slot).card.id == 0) {
        return 0;
    }
    /* Test SLOT_POSITION_CHANGE_BLOCKED by shifting the flag into bit zero. */
    if ((SLOT(player, slot).flags >> 21) & 1) {
        if (player == DUEL_INFO.localPlayer) {
            TURN.actionBlockReason = 3;
        }
        return 0;
    }
    spellImmunity = Ov002_GetSpellImmunityMask(player, slot);
    trapImmunity = Ov002_GetTrapImmunityMask(player, slot);
    if (!Ov002_SlotHasEffect(player, PLAYER_EFFECTS, MESMERIC_CONTROL) &&
            !Ov002_SlotHasEffect(player, PLAYER_EFFECTS, CURSE_OF_FIEND) &&
            !Ov002_SlotHasEffect(player, slot, CURSE_OF_ANUBIS) &&
            !Ov002_SlotHasEffect(player, slot, THE_GRAVE_OF_ENKINDLING) &&
            !Ov002_CountEffectiveSlotLinksById(player, slot, SPELLBINDING_CIRCLE) &&
            !Ov002_CountEffectiveSlotLinksById(player, slot, SHADOW_SPELL) &&
            !Ov002_CountEffectiveSlotLinksById(player, slot, NIGHTMARE_WHEEL) &&
            !Ov002_CountEffectiveSlotLinksById(player, slot, FLINT) &&
            !Ov002_CountEnabledSlotLinksById(player, slot, THE_UNHAPPY_GIRL) &&
            /* Thousand-Eyes Restrict does not stop itself. */
            Ov002_CountActiveCards(THOUSAND_EYES_RESTRICT) -
                    (Ov002_GetSlotCardId(player, slot) == THOUSAND_EYES_RESTRICT) <= 0 &&
            !(Ov002_CountActiveCardsExceptSides(DRAGON_CAPTURE_JAR, player, trapImmunity) != 0 &&
                    SLOT(player, slot).faceUp != 0 &&
                    Ov002_GetSlotType(player, slot) == TYPE_DRAGON) &&
            !(Ov002_CountActiveCardsExceptSides(FINAL_ATTACK_ORDERS, player, trapImmunity) != 0 &&
                    SLOT(player, slot).faceUp != 0)) {
        if (Ov002_IsSlotProhibited(player, slot) != 0) {
            if (player == DUEL_INFO.localPlayer) {
                TURN.actionBlockReason = 0x10;
            }
            return 0;
        }
        if (!EFFECT_ACTIVE(SLOT(player, slot).faceUp, SLOT(player, slot).flags) ||
                !Ov002_SlotHasEffect(player, slot, EFFECT_KEY_POSITION_LOCK)) {
            if ((spellImmunity & 2) > 0 ||
                    (!Ov002_CountActiveCardsOf(1 - player, GRAVITY_AXE_GRARL, -1) &&
                    !Ov002_CountSpellTrapsBelowCounterLimit(1 - player,
                            SWORDS_OF_CONCEALING_LIGHT))) {
                return 1;
            }
        }
    }
    if (player == DUEL_INFO.localPlayer) {
        TURN.actionBlockReason = 0x12;
    }
    return 0;
}
