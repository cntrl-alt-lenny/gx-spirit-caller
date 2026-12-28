#include "../game/ov002_effect_steps.h"

extern int Card_IsMonster(int id);

/* The opponent's graveyard comes first. */
void Ov002_ListCardsForMonstersInBothGraves(int player, int unusedEffectId, int unusedFilter) {
    u32 i;
    Ov002CardWord *card;
    Ov002Player *owner;
    int opponent = 1 - player;

    i = 0;
    if (i < DUEL.players[opponent & 1].graveCount) {
        owner = &DUEL.players[opponent & 1];
        card = owner->grave;
        do {
            if (Card_IsMonster(card->id) != 0) {
                Ov002_AddToCardList(opponent, GRAVE, i);
            }
            i++;
            card++;
        } while (i < owner->graveCount);
    }
    for (i = 0; i < DUEL.players[player & 1].graveCount; i++) {
        if (Card_IsMonster(DUEL.players[player & 1].grave[i].id) != 0) {
            Ov002_AddToCardList(player, GRAVE, i);
        }
    }
}
