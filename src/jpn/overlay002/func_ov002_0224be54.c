#include "../game/ov002_duel.h"

extern int Card_IsMonster(int x);
extern int Card_GetAttackOrUnknown(int x);
extern int Card_IsGravekeeper(int x);
extern int func_ov002_021ca360(int a, int b);
extern int Ov002_SlotHasEffectValue(int a, int b, int c, int d);
extern void Ov002_AddToCardList(int a, int b, int c);

void func_ov002_0224be54(int arg0, int unused1, int unused2) {
    unsigned int i = 0;
    int id;
    Ov002CardWord *p;
    Ov002Player *s;

    if (i < data_ov002_022cf08c.players[arg0 & 1].deckCount) {
        s = &data_ov002_022cf08c.players[arg0 & 1];
        p = s->deck;
        do {
            id = p->id;
            if (Card_IsMonster(id) != 0 && Card_GetAttackOrUnknown(id) <= 0x5dc &&
                Card_IsGravekeeper(id) != 0 && func_ov002_021ca360(arg0, id) != 0) {
                if (Ov002_SlotHasEffectValue(arg0, 11, 0x12a1, p->index * 2 + p->player) == 0) {
                    Ov002_AddToCardList(arg0, 13, i);
                }
            }
            i++;
            p++;
        } while (i < s->deckCount);
    }
}
