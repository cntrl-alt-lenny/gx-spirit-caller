#include "../game/ov002_duel.h"

struct Input {
    unsigned short value;
    unsigned short side : 1;
    unsigned short field : 5;
    unsigned short rest : 10;
    unsigned short pad : 2;
    unsigned short blocked : 1;
    unsigned short rest2 : 13;
};
extern unsigned char data_ov002_022ce1a8[];
extern int data_ov002_022cd664[];

extern int func_ov002_021ae584(int x);
extern unsigned int Ov002_Random(unsigned int x);
extern int Ov002_DrawCards(int a, int b);
extern void Ov002_AddPlayerEffect(int player, int a, int b, int c);
extern void func_ov002_0226b13c(int a, int b, int c, int d);
int Ov002_ResolveGamble(struct Input *p) {
    if (p->blocked) return 0;
    switch (*(int *)(data_ov002_022ce1a8 + 0x5a8)) {
    case 0x80:
        if (data_ov002_022cd664[p->side] == 1)
            data_ov002_022cf08c.dialogResult = Ov002_Random(2);
        else
            func_ov002_021ae584(0x38);
        return 0x7f;
    case 0x7f:
        func_ov002_0226b13c(p->side, p->field, 1, data_ov002_022cf08c.dialogResult);
        return 0x7e;
    case 0x7e:
        if (data_ov002_022cf08c.replyValues[1]) {
            unsigned int side = p->side;
            unsigned int value = data_ov002_022cf08c.players[side & 1].handCount;
            if (value < 5)
                Ov002_DrawCards(side, 5 - value);
        } else {
            Ov002_AddPlayerEffect(p->side, p->value, 0x21, 0);
        }
        return 0xa;
    default: return 0;
    }
}
