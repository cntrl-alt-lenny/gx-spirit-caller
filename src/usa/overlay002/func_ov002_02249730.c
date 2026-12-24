#include "../game/ov002_duel.h"

extern unsigned int Card_GetAttribute(int id);
extern int Card_GetAttackOrUnknown(int unused0);
extern int Card_IsMonster(int x);
extern int func_ov002_021ca360(int arg0, int arg1);
extern int Ov002_SlotHasEffectValue(int arg0, int arg1, int arg2, int arg3);
extern void Ov002_AddToCardList(int player, int kind, int idx);
void func_ov002_02249730(int player, int card, int unused2) {
    unsigned int i = 0;
    int id;
    Ov002CardWord *p;
    Ov002Player *base;
    if (data_ov002_022cf08c.players[player & 1].deckCount > i) {
        base = &data_ov002_022cf08c.players[player & 1];
        p = base->deck;
        do {
            id = p->id;
            if (Card_IsMonster(id) != 0 &&
                Card_GetAttackOrUnknown(id) <= 0x5dc &&
                Card_GetAttribute(id) == Card_GetAttribute(card) &&
                func_ov002_021ca360(player, id) != 0 &&
                Ov002_SlotHasEffectValue(player, 11, 0x12a1, p->index * 2 + p->player) == 0) {
                Ov002_AddToCardList(player, 13, i);
            }
            i++;
            p++;
        } while (i < base->deckCount);
    }
}
