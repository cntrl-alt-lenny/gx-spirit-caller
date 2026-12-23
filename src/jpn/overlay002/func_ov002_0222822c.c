#include "../game/ov002_duel.h"

typedef struct {
    unsigned short f0;
    struct {
        unsigned short side : 1;
        unsigned short idx : 5;
        unsigned short rest : 10;
    } f2;
    struct {
        unsigned short pad : 6;
        unsigned short val : 9;
        unsigned short rest : 1;
    } f4;
} Self;

extern int func_ov002_02206690(Self *s, int x);
extern void func_ov002_0227ab74(int a, void *b, int c, int d, int e);

int func_ov002_0222822c(Self *self, int x) {
    int mode = 1;
    unsigned int val = self->f4.val;
    Ov002Slot *p = &data_ov002_022cf08c.players[self->f2.side & 1].slots[self->f2.idx];
    if (val != p->card.index * 2 + p->card.player) {
        return 0;
    }
    if (func_ov002_02206690(self, x) == 0) {
        return 0;
    }
    if (self->f0 != 0x1472) {
        if (self->f0 == 0x1aca) {
            mode = 2;
        }
    } else {
        mode = 2;
    }
    func_ov002_0227ab74(self->f2.side, &data_ov002_022cf08c.players[self->f2.side & 1].slots[self->f2.idx], 1, mode, 1);
    return 0;
}
