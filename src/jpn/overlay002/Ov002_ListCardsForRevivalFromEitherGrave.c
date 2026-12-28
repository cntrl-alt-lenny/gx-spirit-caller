#include "../game/ov002_effect_steps.h"

extern int Card_IsMonster(int id);
extern int Ov002_CanSpecialSummonFromGrave(int player, int gravePlayer, int graveIndex);

void Ov002_ListCardsForRevivalFromEitherGrave(int player, int unusedEffectId, int unusedFilter) {
    int j;
    int i;
    int side;

    for (i = 0; i < 2; i++) {
        side = player ^ i;
        for (j = 0; j < DUEL.players[side & 1].graveCount; j++) {
            if (Card_IsMonster(DUEL.players[side & 1].grave[j].id) && Ov002_CanSpecialSummonFromGrave(player,
                    side, j)) {
                Ov002_AddToCardList(side, GRAVE, j);
            }
        }
    }
}
