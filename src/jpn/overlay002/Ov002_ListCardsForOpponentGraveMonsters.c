#include "../game/ov002_effect_steps.h"

extern int Card_IsMonster(int id);

void Ov002_ListCardsForOpponentGraveMonsters(int player, int unusedEffectId, int unusedFilter) {
    u32 i = 0;
    Ov002CardWord *card;
    Ov002Player *row;
    int opponent = 1 - player;

    if (i < DUEL.players[opponent & 1].graveCount) {
        row = &DUEL.players[opponent & 1];
        card = row->grave;
        do {
            if (Card_IsMonster(card->id) != 0) {
                Ov002_AddToCardList(opponent, GRAVE, i);
            }
            i++;
            card++;
        } while (i < row->graveCount);
    }
}
