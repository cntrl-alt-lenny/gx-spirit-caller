#include "game/ov002_duel.h"

typedef struct { unsigned short id; unsigned short bit : 1; unsigned short row : 5; } Self;
struct Global { char pad[0x5a8]; int state; };
extern struct Global data_ov002_022ce288;

extern unsigned int func_0202b890(int id);
extern int func_ov002_021c3bdc(int idx);
extern void func_ov002_021d7b44(int player, void *card, int flag);
extern void func_ov002_021d90c0(int a, int b, int c);
extern int func_ov002_021e27c0(int a, int b);
extern void func_ov002_0226afb4(int arg0, int arg1);
extern void func_ov002_0226b094(int a, int b);

int func_ov002_022377f0(Self *self) {
    int i;
    int attr;
    switch (data_ov002_022ce288.state) {
    case 0x80:
        if (func_ov002_021c3bdc(self->bit) == 0) {
            func_ov002_021e27c0(self->bit, 1);
            return 0x78;
        }
        func_ov002_0226afb4(self->bit, self->id);
        return 0x7f;
    case 0x7f:
        i = data_ov002_022cf16c.replyValues[0];
        attr = func_0202b890(data_ov002_022cf16c.players[self->bit & 1].hand[i].id);
        func_ov002_021d7b44(self->bit, &data_ov002_022cf16c.players[self->bit & 1].hand[i], 0);
        func_ov002_021d90c0(self->bit, self->row, attr);
        return 0;
    case 0x78:
        func_ov002_0226b094(1 - self->bit, self->id);
        return 0x77;
    case 0x77:
        func_ov002_021e27c0(self->bit, 0);
        return 0;
    }
    return 0;
}
