#include "game/ov002_areas.h"
#include "game/ov002_duel.h"

extern int Card_IsMonster(int id);
extern int func_0202ef08(int card);
extern int func_ov002_021c33e4(int player, int gravePlayer, int graveIndex);
extern void Ov002_AddToCardList(int player, int area, int sourceIndex);
void Ov002_ListCardsForBatteryCharger(int player, int unused1, int unused2) {
    int side = player & 1;
    unsigned int i = 0;
    unsigned int count = data_ov002_022cf16c.players[side].graveCount;
    if (i < count) {
        int id;
        Ov002CardWord *row;
        row = data_ov002_022cf16c.players[side].grave;
        do {
            id = row->id;
            if (Card_IsMonster(id) != 0 &&
                func_0202ef08(id) != 0 &&
                func_ov002_021c33e4(player, player, i) != 0) {
                Ov002_AddToCardList(player, GRAVE, i);
            }
            i++;
            row++;
        } while (i < data_ov002_022cf16c.players[side].graveCount);
    }
}
