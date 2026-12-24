#include "../game/ov002_duel.h"

extern int Card_IsMonster(unsigned int);
extern int Card_HasSameName(unsigned int, int);
extern int func_ov002_021ca360(int, unsigned int);
extern int Ov002_SlotHasEffectValue(int, int, int, int);
extern void Ov002_AddToCardList(int, int, int);

void func_ov002_0224bd68(int a, int b, int c) {
    unsigned int i = 0;
    unsigned int side = a & 1;
    unsigned int id;
    Ov002CardWord *p;

    if (data_ov002_022cf08c.players[side].deckCount <= i) {
        return;
    }
    p = data_ov002_022cf08c.players[side].deck;
    do {
        id = p->id;
        if (Card_IsMonster(id) != 0 && Card_HasSameName(id, c) != 0 && func_ov002_021ca360(a, id) != 0) {
            if (Ov002_SlotHasEffectValue(a, 11, 0x12a1, p->index * 2 + p->player) == 0) {
                Ov002_AddToCardList(a, 13, i);
            }
        }
        i++;
        p++;
    } while (i < data_ov002_022cf08c.players[side].deckCount);
}
