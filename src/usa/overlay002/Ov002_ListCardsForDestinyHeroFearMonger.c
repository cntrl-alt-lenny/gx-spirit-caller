#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"

extern int Card_IsMonster(int id);
extern int Card_IsDestinyHero(int id);
extern int Ov002_CanSpecialSummonFromGrave(int player, int gravePlayer, int graveIndex);
extern void Ov002_AddToCardList(int player, int area, int sourceIndex);

void Ov002_ListCardsForDestinyHeroFearMonger(int player, int excluded, int unused2) {
    unsigned int i;
    Ov002CardWord *row;
    unsigned int count = gOv002_Duel.players[player & 1].graveCount;
    i = 0;
    if (i < count) {
        row = gOv002_Duel.players[player & 1].grave;
        do {
            int id = row->id;
            if (Card_IsMonster(id) != 0 && Card_IsDestinyHero(id) != 0 && id != excluded && Ov002_CanSpecialSummonFromGrave(player, player, i) != 0) {
                Ov002_AddToCardList(player, GRAVE, i);
            }
            i++;
            row++;
        } while (i < gOv002_Duel.players[player & 1].graveCount);
    }
}
