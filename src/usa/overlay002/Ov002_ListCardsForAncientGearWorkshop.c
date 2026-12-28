#include "../game/ov002_effect_choices.h"
#include "../game/ov002_field.h"

extern int Card_IsMonster(int id);
extern int Card_IsAncientGear(int id);

/* Lists the Ancient Gear monsters in the player's Graveyard. */
void Ov002_ListCardsForAncientGearWorkshop(int player, int unusedCard, int unusedArg) {
    u32 i;

    for (i = 0; i < DUEL.players[player & 1].graveCount; i++) {
        int id = DUEL.players[player & 1].grave[i].id;

        if (Card_IsMonster(id) != 0) {
            if (Card_IsAncientGear(id) != 0) {
                Ov002_AddToCardList(player, GRAVE, i);
            }
        }
    }
}
