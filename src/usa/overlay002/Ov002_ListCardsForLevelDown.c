#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"

extern unsigned int Card_GetLevel(int id);
extern int Card_GetLvFamily(int id);
extern int Card_IsMonster(int id);
extern int func_ov002_021ca310(int arg0, int arg1);
extern int func_ov002_021b9ac0(Ov002CardWord *p);
extern void Ov002_AddToCardList(int player, int area, int sourceIndex);
void Ov002_ListCardsForLevelDown(int player, int arg1, int packedArg) {
    unsigned int packed = packedArg;
    int other = (unsigned short)(packed >> 16);
    int id = (unsigned short)packed;
    int level = (int)Card_GetLevel(id);
    int type = Card_GetLvFamily(id);
    unsigned int idx = 0;
    unsigned int cnt = data_ov002_022cf08c.players[other & 1].graveCount;
    if (cnt > idx) {
        int card;
        Ov002CardWord *row = data_ov002_022cf08c.players[other & 1].grave;
        Ov002CardWord *own = data_ov002_022cf08c.players[player & 1].grave;
        Ov002Player *base = &data_ov002_022cf08c.players[other & 1];
        do {
            card = row->id;
            if (Card_IsMonster(card) != 0 && (int)Card_GetLevel(card) < level && type == Card_GetLvFamily(card) && func_ov002_021ca310(player, card) != 0 && func_ov002_021b9ac0(own) != 0)
                Ov002_AddToCardList(other, GRAVE, idx);
            idx++;
            row++;
            own++;
        } while (idx < base->graveCount);
    }
}
