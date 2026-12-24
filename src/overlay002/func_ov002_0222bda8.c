#include "game/ov002_duel.h"

struct Self { unsigned short id; unsigned short side:1; unsigned short rest:15; };
extern char data_ov002_022ce288[];

extern int func_0202e234(int x);
extern int func_ov002_021bc618(int arg0);
extern int func_ov002_021ca2b8(int a);
extern int func_ov002_021ca440(int arg0, int arg1);
extern void func_ov002_021d7970(void *arg0, int arg1, int arg2);
extern void func_ov002_0226af94(int arg0, int arg1, int arg2);
extern void func_ov002_0227adb8(int side, void *p, int c, int d);
int func_ov002_0222bda8(struct Self *self) {
    int slot;
    int card;
    switch (*(int *)(data_ov002_022ce288 + 0x5a8)) {
    case 0x80:
        if (!func_ov002_021bc618(self->side)) return 0;
        if (!func_ov002_021ca2b8(self->side)) return 0;
        if (!data_ov002_022cf16c.players[self->side & 1].handCount) return 0;
        func_ov002_0226af94(1 - self->side, self->id, 0);
        return 0x7f;
    case 0x7f:
        slot = data_ov002_022cf16c.replyValues[0];
        card = data_ov002_022cf16c.players[self->side & 1].hand[slot].id;
        if (func_0202e234(card) && func_ov002_021ca440(self->side, card)) {
            func_ov002_0227adb8(self->side, &data_ov002_022cf16c.players[self->side & 1].hand[slot], 1, 0);
        } else {
            func_ov002_021d7970((void *)self->side, slot, 0);
        }
        return 0;
    }
    return 0;
}
