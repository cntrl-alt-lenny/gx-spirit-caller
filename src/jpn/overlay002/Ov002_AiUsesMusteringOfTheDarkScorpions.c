#include "../game/ov002_duel.h"

struct S { u16 a; u16 side : 1; u16 rest : 15; };

extern int Ov002_CanSpecialSummon(int a);
extern int Ov002_FindFreeSpellZone(int a);
extern int Card_IsMonster(int a);
extern int Card_IsDarkScorpion(int a);

int Ov002_AiUsesMusteringOfTheDarkScorpions(struct S *p)
{
    u32 i;
    u32 id;

    if (Ov002_CanSpecialSummon(p->side) == 0) {
        return 0;
    }
    if (Ov002_FindFreeSpellZone(p->side) == 0) {
        return 0;
    }
    i = 0;
    if (i < data_ov002_022cf08c.players[p->side & 1].handCount) {
        do {
            id = data_ov002_022cf08c.players[p->side & 1].hand[i].id;
            if (Card_IsMonster(id) != 0 && Card_IsDarkScorpion(id) != 0) {
                return 1;
            }
            i++;
        } while (i < data_ov002_022cf08c.players[p->side & 1].handCount);
    }
    return 0;
}
