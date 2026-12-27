#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"

extern unsigned int Card_GetType(int id);
extern unsigned int Card_GetIcon(int id);
extern int Ov002_IsSpellTrapSetBlocked(int arg0);
extern int Ov002_FindFreeSpellZone(int self);
extern void Ov002_AddToCardList(int player, int area, int sourceIndex);
void Ov002_ListCardsForAncientGearDrill(int a, int unused1, int unused2) {
    int player = a & 1;
    u32 i = 0;
    Ov002CardWord *p;
    Ov002Player *base;
    if (i < data_ov002_022cf08c.players[player].deckCount) {
        base = &data_ov002_022cf08c.players[(u32)player];
        p = base->deck;
        do {
            int id = p->id;
            if (Card_GetType(id) == 0x16 && Ov002_IsSpellTrapSetBlocked(id) == 0) {
                if (Ov002_FindFreeSpellZone(a) >= 0 || Card_GetIcon(id) == 2)
                    Ov002_AddToCardList(a, DECK, i);
            }
            i++;
            p++;
        } while (i < base->deckCount);
    }
}
