#include "../game/ov002_field.h"
#include "game/ov002_ai_cards.h"
#include "../game/ov002_field_counts.h"
#include "../game/ov002_slot_stats.h"

enum { FIELD_SPELL_ICON = 2 };

extern unsigned int Card_GetIcon(int id);

/* Whether the card has a zone to go to. A Field Spell always has one, unless Spatial Collapse is
 * active, the field zone is empty and the player already has five cards. */
int Ov002_HasSpellZoneForCard(int player, int cardId) {
    if (Card_GetIcon(cardId) == FIELD_SPELL_ICON) {
        if (Ov002_CountActiveCards(SPATIAL_COLLAPSE) != 0) {
            int id = SLOT(player, FIELD_SLOT).card.id;
            if (id == 0 && Ov002_CountFieldCardsIncludingBattle(player) >= 5) {
                return 0;
            }
        }
        return 1;
    }
    return Ov002_FindFreeSpellZone(player) >= 0;
}
