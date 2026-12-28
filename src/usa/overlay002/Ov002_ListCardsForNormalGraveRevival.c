#include "../game/ov002_effect_steps.h"

extern int Card_GetFrame(int id);
extern int Card_IsMonster(int id);
extern int Ov002_CanSpecialSummonFromGrave(int player, int gravePlayer, int graveIndex);

void Ov002_ListCardsForNormalGraveRevival(int player, int unusedEffectId, int unusedFilter) {
    int side = player & 1;
    unsigned int i = 0;
    Ov002CardWord *row;

    if (DUEL.players[side].graveCount <= i) {
        return;
    }
    row = DUEL.players[side].grave;
    do {
        int id = row->id;
        if (Card_IsMonster(id) != 0 && Card_GetFrame(id) == 0 && Ov002_CanSpecialSummonFromGrave(player, player,
                i) != 0) {
            Ov002_AddToCardList(player, GRAVE, i);
        }
        i++;
        row++;
    } while (i < DUEL.players[side].graveCount);
}
