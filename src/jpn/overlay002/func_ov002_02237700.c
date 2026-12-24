#include "../game/ov002_duel.h"

typedef struct { unsigned short id; unsigned short bit : 1; unsigned short row : 5; } Self;
struct Global { char pad[0x5a8]; int state; };
extern struct Global data_ov002_022ce1a8;

extern unsigned int func_0202b83c(int id);
extern int func_ov002_021c3afc(int idx);
extern void func_ov002_021d7a54(int player, void *card, int flag);
extern void func_ov002_021d8fd0(int a, int b, int c);
extern int func_ov002_021e26d0(int a, int b);
extern void func_ov002_0226aec4(int arg0, int arg1);
extern void func_ov002_0226afa4(int a, int b);

int func_ov002_02237700(Self *self) {
    int i;
    int attr;
    switch (data_ov002_022ce1a8.state) {
    case 0x80:
        if (func_ov002_021c3afc(self->bit) == 0) {
            func_ov002_021e26d0(self->bit, 1);
            return 0x78;
        }
        func_ov002_0226aec4(self->bit, self->id);
        return 0x7f;
    case 0x7f:
        i = data_ov002_022cf08c.replyValues[0];
        attr = func_0202b83c(data_ov002_022cf08c.players[self->bit & 1].hand[i].id);
        func_ov002_021d7a54(self->bit, &data_ov002_022cf08c.players[self->bit & 1].hand[i], 0);
        func_ov002_021d8fd0(self->bit, self->row, attr);
        return 0;
    case 0x78:
        func_ov002_0226afa4(1 - self->bit, self->id);
        return 0x77;
    case 0x77:
        func_ov002_021e26d0(self->bit, 0);
        return 0;
    }
    return 0;
}
