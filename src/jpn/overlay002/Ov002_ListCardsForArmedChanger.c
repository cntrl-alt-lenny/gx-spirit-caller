#include "../game/ov002_battle.h"
#include "../game/card_text.h"
#include "../game/ov002_leave_field.h"
#include "../game/ov002_list_actions.h"

extern unsigned int Card_GetIcon(int id);
extern int Card_GetAttackOrUnknown(int id);

/* With bit 28 of the filter: Graveyard monsters with at most the ATK in its low bits. Otherwise
 * the filter is a hand index, listed if it is an Equip card (icon 3) that would go to the
 * Graveyard. */
void Ov002_ListCardsForArmedChanger(int player, int unusedEffectId, int filter) {
    unsigned int value = filter;
    if (value & 0x10000000) {
        unsigned int i;

        for (i = 0; i < DUEL.players[player & 1].graveCount; i++) {
            int id = DUEL.players[player & 1].grave[i].id;
            if (Card_IsMonster(id) != 0 &&
                    (unsigned int)Card_GetAttackOrUnknown(id) <= (value & 0x0fffffff)) {
                Ov002_AddToCardList(player, GRAVE, i);
            }
        }
    } else {
        if (Card_GetIcon(DUEL.players[player & 1].hand[value].id) == 3) {
            if (Ov002_GoesToGrave(COPY(DUEL.players[player & 1].hand[value])) != 0) {
                Ov002_AddToCardList(player, HAND, value);
            }
        }
    }
}
