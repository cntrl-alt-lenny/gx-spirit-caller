#include "../game/ov002_effect_steps.h"
#include "game/ov002_ai_cards.h"

extern int Ov002_GetSlotLinkKind(int player, int slot, int sourcePlayer, int sourceSlot);

/* An own monster that the card may target. Monster Recovery also needs the player to own it,
 * Elemental Hero Tempest that this card has no link to it yet. */
int Ov002_FitsSlotOwnMonsterByOwnerOrLink(Ov002Effect *effect, int player, int slot) {
    int id = SLOT(player, slot).card.id;
    if (player != effect->player) {
        return 0;
    }
    if (slot >= MONSTER_SLOTS) {
        return 0;
    }
    if (id == 0) {
        return 0;
    }
    if (Ov002_CanTargetSlot(effect, player, slot) == 0) {
        return 0;
    }
    if (Ov002_IsSlotUnaffectedByEffect(effect, player, slot) != 0) {
        return 0;
    }
    switch (effect->id) {
    case MONSTER_RECOVERY:
        if (effect->player != SLOT(player, slot).card.player) {
            return 0;
        }
        break;
    case ELEMENTAL_HERO_TEMPEST:
        if (Ov002_GetSlotLinkKind(player, slot, effect->player, effect->slot) != 0) {
            return 0;
        }
        break;
    }
    return 1;
}
