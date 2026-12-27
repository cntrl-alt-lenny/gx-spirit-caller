#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"

extern unsigned int Card_GetType(int id);
extern int Card_GetAttackOrUnknown(int id);
extern int Ov002_SlotHasEffectValue(int side, int slot, int effectId, int value);
extern void Ov002_AddToCardList(int player, int area, int sourceIndex);
void Ov002_ListCardsForSameTypeSearchUpTo1500Atk(int a, int b, int unused2) {
    int player = a & 1;
    u32 i = 0;
    int id;
    Ov002CardWord *p;
    Ov002Player *base;
    if (i < data_ov002_022cf08c.players[player].deckCount) {
        base = &data_ov002_022cf08c.players[(u32)player];
        p = base->deck;
        do {
            id = p->id;
            if (Card_GetType(id) == Card_GetType(b) && Card_GetAttackOrUnknown(id) <= 0x5dc) {
                if (Ov002_SlotHasEffectValue(a, PLAYER_EFFECTS, 0x12a1, p->index * 2 + p->player)
                        == 0)
                    Ov002_AddToCardList(a, DECK, i);
            }
            i++;
            p++;
        } while (i < base->deckCount);
    }
}
