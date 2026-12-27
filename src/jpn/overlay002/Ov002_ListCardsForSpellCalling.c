#include "game/ov002_areas.h"
#include "ov002_core.h"

extern int data_ov002_022cf09c[];
extern int Ov002_FindFreeSpellZone(int self);
extern int Card_GetType(int id);
extern int Card_GetIcon(int id);
extern int Ov002_IsSpellTrapSetBlocked(int id);
extern void Ov002_AddToCardList(int player, int area, int sourceIndex);

/* Ov002_ListCardsForSpellCalling: gate Ov002_FindFreeSpellZone(player)>=0, then scan
 * player's 0x260 id-array (bounded by data_ov002_022cf09c count) firing
 * Ov002_AddToCardList(player,13,i) when Card_GetType(id)==22,
 * Card_GetIcon(id)==5, Ov002_IsSpellTrapSetBlocked(id)==0. */
void Ov002_ListCardsForSpellCalling(int player, int unused1, int unused2) {
    if (Ov002_FindFreeSpellZone(player) < 0)
        return;

    unsigned int count =
        *(unsigned int *)((char *)data_ov002_022cf09c + (player & 1) * 0x868);
    unsigned int i = 0;
    if (i < count) {
        struct Ov002Slot *arr = (struct Ov002Slot *)((char *)data_ov002_022cf08c +
                                                       (player & 1) * 0x868 + 0x260);
        do {
            int id = arr[i].id;
            if (Card_GetType(id) == 22) {
                if (Card_GetIcon(id) == 5) {
                    if (Ov002_IsSpellTrapSetBlocked(id) == 0) {
                        Ov002_AddToCardList(player, DECK, i);
                    }
                }
            }
            i++;
        } while (i < *(unsigned int *)(data_ov002_022cf08c + (player & 1) * 0x868 + 0x10));
    }
}
