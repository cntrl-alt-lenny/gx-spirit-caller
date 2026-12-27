#include "game/ov002_areas.h"

/* Ov002_ListCardsForReturnSoul: for both players, post kind 14 for each slot whose
 * id maps nonzero, flag bit20 clear and bit19 set. */
#include "ov002_core.h"
extern int Card_IsMonster(int id);
struct Ov002Slot2 { unsigned int id : 13; unsigned int pad : 6; unsigned int a : 1; unsigned int b : 1; };
struct Ov002Row { char pad[0x14]; unsigned int count; struct Ov002Slot2 slots[1]; };
void Ov002_ListCardsForReturnSoul(int player, int unused1, int unused2) {
    unsigned int j;
    int i;
    int p;
    struct Ov002Slot2 *s;
    struct Ov002Row *row;
    for (i = 0; i < 2; i++) {
        p = player ^ i;
        row = (struct Ov002Row *)((char *)data_ov002_022cf16c + (p & 1) * 0x868);
        j = 0;
        if (j < row->count) {
            s = (struct Ov002Slot2 *)((char *)row + 0x418);
            do {
                if (Card_IsMonster(s->id) != 0 && s->b == 0 && s->a != 0)
                    Ov002_AddToCardList(p, GRAVE, j);
                j++;
                s++;
            } while (j < row->count);
        }
    }
}
