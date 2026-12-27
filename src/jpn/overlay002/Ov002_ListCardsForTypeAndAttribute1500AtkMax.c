#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"

extern unsigned int Card_GetType(int id);
extern unsigned int Card_GetAttribute(int id);
extern int Card_GetAttackOrUnknown(int id);
extern int Card_IsMonster(int id);
extern int Ov002_SlotHasEffectValue(int side, int slot, int effectId, int value);
extern int func_ov002_021ca360(int arg0, int arg1);
extern void Ov002_AddToCardList(int player, int area, int sourceIndex);
void Ov002_ListCardsForTypeAndAttribute1500AtkMax(int player, int card, int unused2) {
    unsigned int i = 0;
    if (data_ov002_022cf08c.players[player & 1].deckCount > i) {
        int id;
        Ov002CardWord *e = data_ov002_022cf08c.players[player & 1].deck;
        Ov002Player *base = &data_ov002_022cf08c.players[player & 1];
        do {
            id = e->id;
            if (Card_IsMonster(id) != 0 &&
                Card_GetAttackOrUnknown(id) <= 0x5dc &&
                Card_GetAttribute(id) == Card_GetAttribute(card) &&
                Card_GetType(id) == Card_GetType(card) &&
                func_ov002_021ca360(player, id) != 0 &&
                Ov002_SlotHasEffectValue(player, PLAYER_EFFECTS, 0x12a1, e->index * 2 + e->player)
                        == 0) {
                Ov002_AddToCardList(player, DECK, i);
            }
            i++;
            e++;
        } while (i < base->deckCount);
    }
}
