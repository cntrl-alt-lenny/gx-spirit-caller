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
extern unsigned int func_ov002_021afff0(unsigned int x);
extern int func_ov002_021e0f5c(int a, int b, int unused, int d);
extern void func_ov002_021e267c(int player, int a, int b, int c);
extern void func_ov002_0226b13c(int a, int b, int c, int d);
int func_ov002_02218884(struct Input *p) {
    if (p->blocked) return 0;
    switch (*(int *)(data_ov002_022ce1a8 + 0x5a8)) {
    case 0x80:
        if (data_ov002_022cd664[p->side] == 1)
            data_ov002_022cf08c.dialogResult = func_ov002_021afff0(2);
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
                func_ov002_021e0f5c(side, 5 - value, (int)&data_ov002_022cf08c.players[0].handCount, side & 1);
        } else {
            func_ov002_021e267c(p->side, p->value, 0x21, 0);
        }
        return 0xa;
    default: return 0;
    }
}
