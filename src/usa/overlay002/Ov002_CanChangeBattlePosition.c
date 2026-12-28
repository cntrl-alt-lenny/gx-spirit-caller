#include "../game/ov002_battle.h"
#include "../game/ov002_turn.h"
#include "game/ov002_decision_cards.h"

enum { GRAVITY_AXE_GRARL = 0x165e };
enum { TYPE_DRAGON = 1 };

/* The offsets are worked out once and added to the labels of the two members. */
#define SLOT_FLAGS (*(u32 *)(gOv002_Duel_SlotFlags + row + entry))
#define SLOT_ACTIVE (*(u16 *)(gOv002_Duel_SlotActive + row + entry))

extern int Ov002_SlotHasEffect(int player, int slot, int effectId);
extern int Ov002_CountEffectiveSlotLinksById(int player, int slot, int sourceId);
extern int Ov002_CountEnabledSlotLinksById(int player, int slot, int sourceId);
extern int Ov002_GetSlotCardId(int player, int slot);
extern int Ov002_CountActiveCardsOf(int player, int id, int except);
extern int Ov002_CountActiveCards(int id);
extern int Ov002_CountActiveCardsExceptSides(int cardId, int player, int immunity);
extern int Ov002_CountSpellTrapsBelowCounterLimit(int player, int cardId);
extern int Ov002_IsSlotProhibited(int player, int slot);
extern int Ov002_GetSpellImmunityMask(int player, int slot);
extern int Ov002_GetTrapImmunityMask(int player, int slot);
extern int Ov002_GetSlotType(int player, int slot);

/* A refusal for the local player, except for an empty slot, also leaves a number in DUEL.unk1d80, here
 * TURN.unkd80. */
int Ov002_CanChangeBattlePosition(int player, int slot) {
    int spellImmunity, trapImmunity;
    u32 entry = SLOT_OFFSET(slot);
    int row = PLAYER_OFFSET(player);

    if (((Ov002Player *)((char *)&DUEL + row))->slots[slot].card.id == 0) {
        return 0;
    }
    /* SLOT_POSITION_CHANGE_BLOCKED */
    if ((SLOT_FLAGS >> 21) & 1) {
        if (player == DUEL_INFO.localPlayer) {
            TURN.unkd80 = 3;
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
                    SLOT_ACTIVE != 0 && Ov002_GetSlotType(player, slot) == TYPE_DRAGON) &&
            !(Ov002_CountActiveCardsExceptSides(FINAL_ATTACK_ORDERS, player, trapImmunity) != 0 &&
                    SLOT_ACTIVE != 0)) {
        if (Ov002_IsSlotProhibited(player, slot) != 0) {
            if (player == DUEL_INFO.localPlayer) {
                TURN.unkd80 = 0x10;
            }
            return 0;
        }
        if (!EFFECT_ACTIVE(SLOT_ACTIVE, SLOT_FLAGS) ||
                !Ov002_SlotHasEffect(player, slot, GOBLIN_ATTACK_FORCE)) {
            if ((spellImmunity & 2) > 0 ||
                    (!Ov002_CountActiveCardsOf(1 - player, GRAVITY_AXE_GRARL, -1) &&
                    !Ov002_CountSpellTrapsBelowCounterLimit(1 - player, SWORDS_OF_CONCEALING_LIGHT))) {
                return 1;
            }
        }
    }
    if (player == DUEL_INFO.localPlayer) {
        TURN.unkd80 = 0x12;
    }
    return 0;
}
