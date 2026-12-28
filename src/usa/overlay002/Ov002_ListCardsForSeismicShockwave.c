#include "../game/ov002_effect_choices.h"
#include "../game/ov002_field.h"

#define TYPE_DINOSAUR 9

extern u32 Card_GetType(int id);

/* Lists the Dinosaurs in the player's Graveyard. */
void Ov002_ListCardsForSeismicShockwave(int player, int unusedCard, int unusedArg) {
    u32 i;

    for (i = 0; i < DUEL.players[player & 1].graveCount; i++) {
        if (Card_GetType(DUEL.players[player & 1].grave[i].id) == TYPE_DINOSAUR) {
            Ov002_AddToCardList(player, GRAVE, i);
        }
    }
}
