#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"

extern int Card_IsMonster(int id);
extern int Card_IsDestinyHero(int id);
extern int func_ov002_021c3304(int player, int gravePlayer, int graveIndex);
extern void Ov002_AddToCardList(int player, int area, int sourceIndex);

void Ov002_ListCardsForDestinyMirage(int player, int unused1, int unused2) {
    unsigned int i;
    Ov002CardWord *row2;
    Ov002Player *base2;
    Ov002CardWord *row;
    Ov002Player *base;
    int other;
    unsigned int j;
    int side = player & 1;
    unsigned int count = data_ov002_022cf08c.players[side].graveCount;
    i = 0;
    if (i < count) {
        row = data_ov002_022cf08c.players[side].grave;
        base = &data_ov002_022cf08c.players[side];
        do {
            int id = row->id;
            if (Card_IsMonster(id) != 0 && Card_IsDestinyHero(id) != 0 && row->fromEarlierTurn == 0 && row->destroyed != 0 && func_ov002_021c3304(player, player, i) != 0) {
                Ov002_AddToCardList(player, GRAVE, i);
            }
            i++;
            row++;
        } while (i < base->graveCount);
    }
    other = 1 - player;
    side = other & 1;
    count = data_ov002_022cf08c.players[side].graveCount;
    j = 0;
    if (j < count) {
        base2 = &data_ov002_022cf08c.players[side];
        row2 = base2->grave;
        do {
            int id = row2->id;
            if (Card_IsMonster(id) != 0 && Card_IsDestinyHero(id) != 0 && row2->fromEarlierTurn == 0 && row2->destroyed != 0 && func_ov002_021c3304(player, other, j) != 0) {
                Ov002_AddToCardList(other, GRAVE, j);
            }
            j++;
            row2++;
        } while (j < base2->graveCount);
    }
}
