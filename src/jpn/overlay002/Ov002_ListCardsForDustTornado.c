#include "../game/ov002_effect_steps.h"
#include "../game/card_text.h"

enum { ICON_FIELD = 2 };

extern int Card_IsBackRowSettableMonster(int x);
extern u32 Card_GetIcon(int id);

/* Lists one hand card if it can be set in the back row. A Field Spell needs no free zone there. */
void Ov002_ListCardsForDustTornado(int player, int unusedEffectId, int handIndex) {
    int id = DUEL.players[player & 1].hand[handIndex].id;

    if (Card_IsMonster(id) != 0 && Card_IsBackRowSettableMonster(id) == 0) {
        return;
    }
    if (Ov002_IsSpellTrapSetBlocked(id) != 0) {
        return;
    }
    if (Ov002_FindFreeSpellZone(player) < 0 && Card_GetIcon(id) != ICON_FIELD) {
        return;
    }
    Ov002_AddToCardList(player, HAND, handIndex);
}
