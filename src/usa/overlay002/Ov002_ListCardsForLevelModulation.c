#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"

extern int Card_IsMonster(int id);
extern int Card_IsLvMonster(int id);
extern int func_ov002_021ca310(int arg0, int arg1);
extern int func_ov002_021b9ac0(Ov002CardWord *p);
extern void Ov002_AddToCardList(int player, int area, int sourceIndex);
void Ov002_ListCardsForLevelModulation(int player, int unused1, int unused2) {
    int b0 = player & 1;
    unsigned int i = 0;
    if (data_ov002_022cf08c.players[b0].graveCount > i) {
        Ov002CardWord *row = data_ov002_022cf08c.players[b0].grave;
        Ov002Player *base = &data_ov002_022cf08c.players[b0];
        do {
            int id = row->id;
            if (Card_IsMonster(id) != 0 && Card_IsLvMonster(id) != 0 &&
                func_ov002_021ca310(player, id) != 0 && func_ov002_021b9ac0(row) != 0) {
                Ov002_AddToCardList(player, GRAVE, i);
            }
            i++;
            row++;
        } while (i < base->graveCount);
    }
}
