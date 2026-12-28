#include "../game/ov002_effect_steps.h"

extern int Card_IsMonster(int id);
extern int Card_IsGravekeeper(int id);
extern int Ov002_CanSpecialSummonFromGrave(int player, int gravePlayer, int graveIndex);

void Ov002_ListCardsForGravekeeperRevival(int player, int unusedEffectId, int unusedFilter) {
    unsigned int i = 0;
    Ov002CardWord *slot;

    if (DUEL.players[player & 1].graveCount <= i) {
        return;
    }
    slot = DUEL.players[player & 1].grave;
    do {
        int id = slot->id;
        if (Card_IsMonster(id) != 0 && Card_IsGravekeeper(id) != 0 && Ov002_CanSpecialSummonFromGrave(player,
                player, i) != 0) {
            Ov002_AddToCardList(player, GRAVE, i);
        }
        i++;
        slot++;
    } while (i < DUEL.players[player & 1].graveCount);
}
