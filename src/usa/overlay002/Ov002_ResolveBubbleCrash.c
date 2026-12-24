#include "ov002_core.h"

typedef unsigned short u16;

struct S02223244 { u16 b0 : 1; u16 f1 : 5; };

extern int  Ov002_CountFieldCardsIncludingBattle(int player);
extern int Ov002_CountSlotsWhere(void *self, int (*fn)());
extern void func_ov002_0226afa4(int arg0, int arg1);
extern void func_ov002_0226af44(int arg0, int arg1, int arg2);
extern int  Ov002_FindInHand(unsigned int bit, unsigned int field9);
extern void Ov002_SendHandCardToGrave(void *a, void *b, void *c);
extern int  Ov002_SendSlotToGrave(int a, int b, int c);
extern int func_ov002_021f2bb8(void *self, int player, int idx);
extern char data_ov002_022d0d8c[];

int Ov002_ResolveBubbleCrash(struct Ov002Self *self) {
    int state = CE288->f_5a8;
    int player = CE288->f_5ac;

    switch (state) {
    case 0x80:
        CE288->f_5ac = D016C->f_cec;
        func_ov002_021e2a4c();
        return 0x7f;

    case 0x7f: {
        unsigned int row = *(unsigned int *)(data_ov002_022cf098 + (player & 1) * 0x868);
        unsigned int total = row + Ov002_CountFieldCardsIncludingBattle(player);
        if (total <= 5) return 0x78;
        if (row == 0) {
            if (Ov002_CountSlotsWhere(self, func_ov002_021f2bb8) == 0) return 0x78;
        }
        func_ov002_0226afa4(player, self->f0);
        return 0x7e;
    }

    case 0x7e: {
        unsigned int row = *(unsigned int *)(data_ov002_022cf098 + (player & 1) * 0x868);
        unsigned int total = row + Ov002_CountFieldCardsIncludingBattle(player);
        if (total <= 5) return 0x78;
        if (row == 0) {
            if (Ov002_CountSlotsWhere(self, func_ov002_021f2bb8) == 0) return 0x78;
        }
        {
            struct S02223244 *s2 = (struct S02223244 *)((char *)self + 2);
            func_ov002_0226af44(player, self->f0, (u16)((unsigned char)s2->b0 | ((unsigned char)s2->f1 << 8)));
        }
        return 0x7d;
    }

    case 0x7d: {
        int val = Ov002_FindInHand(player, *(u16 *)(data_ov002_022d0d8c + 0xb2));
        if (val >= 0) {
            int *row = (int *)(data_ov002_022cf08c + (player & 1) * 0x868 + 0x120);
            Ov002_SendHandCardToGrave((void *)player, (void *)(row + val), (void *)0);
        } else {
            int byte = (*(u16 *)(data_ov002_022d0d8c + 0xb0) >> 8) & 0xff;
            Ov002_SendSlotToGrave((int)self, player, byte);
        }
        return 0x7e;
    }

    case 0x78:
        if (player == D016C->f_cec) {
            CE288->f_5ac = player ^ 1;
            return 0x7f;
        }
        func_ov002_021e2b6c();
        return 0;
    }
    return 0;
}
