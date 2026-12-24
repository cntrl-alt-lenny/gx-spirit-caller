#include "../game/ov002_duel.h"

extern unsigned int Card_GetType(int id);
extern int Card_IsMonster(int x);
extern int Ov002_SlotHasEffectValue(int a, int b, int c, int d);
extern void Ov002_AddToCardList(int a, int b, int c);
extern char data_ov002_022cf09c[];

void func_ov002_0224b5a4(int player, int unused, int mode) {
    switch (mode) {
    case 0: {
        int side = player & 1;
        unsigned int i = 0;
        int offset = side * 0x868;
        Ov002CardWord *p;
        Ov002Player *base;
        if (*(unsigned int *)(data_ov002_022cf09c + offset) > i) {
            base = &data_ov002_022cf08c.players[side];
            p = base->deck;
            do {
                if (Card_IsMonster(p->id) != 0) {
                    if (Ov002_SlotHasEffectValue(player, 11, 0x12a1, p->index * 2 + p->player) == 0) {
                        Ov002_AddToCardList(player, 13, i);
                    }
                }
                i++;
                p++;
            } while (i < base->deckCount);
        }
        break;
    }
    case 1: {
        int side = player & 1;
        int offset = side * 0x868;
        Ov002CardWord *p;
        Ov002Player *base;
        unsigned int i = 0;
        if (*(unsigned int *)(data_ov002_022cf09c + offset) > i) {
            base = &data_ov002_022cf08c.players[side];
            p = base->deck;
            do {
                if (Card_GetType(p->id) == 0x16) {
                    Ov002_AddToCardList(player, 13, i);
                }
                i++;
                p++;
            } while (i < base->deckCount);
        }
        break;
    }
    case 2: {
        int side = player & 1;
        int offset = side * 0x868;
        Ov002CardWord *p;
        Ov002Player *base;
        unsigned int i = 0;
        if (*(unsigned int *)(data_ov002_022cf09c + offset) > i) {
            base = &data_ov002_022cf08c.players[side];
            p = base->deck;
            do {
                if (Card_GetType(p->id) == 0x17) {
                    Ov002_AddToCardList(player, 13, i);
                }
                i++;
                p++;
            } while (i < base->deckCount);
        }
        break;
    }
    }
}
