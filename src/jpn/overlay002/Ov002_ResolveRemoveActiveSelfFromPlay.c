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

extern int func_ov002_021de4e4(int a, int b, int c);
int Ov002_ResolveRemoveActiveSelfFromPlay(Self *self) {
    unsigned int side = self->f2.side;
    unsigned int idx = self->f2.idx;
    unsigned int val = self->f4.val;
    Ov002Slot *p = &data_ov002_022cf08c.players[side & 1].slots[idx];
    if (val != p->card.index * 2 + p->card.player) return 0;
    if (data_ov002_022cf08c.players[side & 1].slots[idx].active == 0) return 0;
    func_ov002_021de4e4(side, idx, 0);
    return 0;
}
