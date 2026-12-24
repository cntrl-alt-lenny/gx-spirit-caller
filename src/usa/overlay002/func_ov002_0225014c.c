#include "../game/ov002_duel.h"

extern unsigned int Card_GetType(int id);
extern unsigned int Card_GetAttribute(int id);
extern int Card_GetAttackOrUnknown(int unused0);
extern int Card_IsMonster(int x);
extern int Ov002_SlotHasEffectValue(int arg0, int arg1, int arg2, int arg3);
extern int func_ov002_021ca360(int arg0, int arg1);
extern void Ov002_AddToCardList(int player, int kind, int idx);
void func_ov002_0225014c(int player, int card, int unused2) {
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
                Ov002_SlotHasEffectValue(player, 11, 0x12a1, e->index * 2 + e->player) == 0) {
                Ov002_AddToCardList(player, 13, i);
            }
            i++;
            e++;
        } while (i < base->deckCount);
    }
}
