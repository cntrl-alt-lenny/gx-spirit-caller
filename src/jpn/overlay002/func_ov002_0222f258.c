#include "../game/ov002_duel.h"

struct F222f348_Self {
    unsigned short f0;
    struct {
        unsigned short bit0 : 1;
        unsigned short rest : 15;
    } f2;
};

struct F222f348_State {
    char pad[0x5a8];
    int state;
    int pad2;
    int flag;
};

extern struct F222f348_State data_ov002_022ce1a8;

extern void func_ov002_021d70f0(int a, int b, int c);
extern int func_ov002_021e277c(int a);
extern int func_ov002_021e0f5c();

int func_ov002_0222f258(struct F222f348_Self *self) {
    int p = 1 - self->f2.bit0;
    switch (data_ov002_022ce1a8.state) {
    case 0x80:
        data_ov002_022ce1a8.flag = 0;
    case 0x7f: {
        if (data_ov002_022cf08c.players[p & 1].handCount != 0) {
            if (p != data_ov002_022cf08c.players[p & 1].hand[0].player) {
                data_ov002_022ce1a8.flag = 1;
            }
            func_ov002_021d70f0(p, 0, 1);
            return 0x7f;
        }
        return 0x7e;
    }
    case 0x7e:
        func_ov002_021e277c(p);
        if (data_ov002_022ce1a8.flag != 0) {
            func_ov002_021e277c(1 - p);
        }
        return 0x7d;
    case 0x7d:
        func_ov002_021e0f5c(p, 2);
        return 0;
    default:
        return 0;
    }
}
