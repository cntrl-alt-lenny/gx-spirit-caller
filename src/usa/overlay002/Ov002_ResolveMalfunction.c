#include "../game/ov002_duel.h"

struct Ov002W2 {
    unsigned short a : 1;
    unsigned short idx : 5;
    unsigned short rest : 10;
};

struct Ov002W4 {
    unsigned short b0 : 1;
    unsigned short b1 : 1;
    unsigned short b2 : 1;
    unsigned short b3 : 1;
    unsigned short mid : 2;
    unsigned short val : 9;
    unsigned short top : 1;
};

struct Ov002Ent {
    unsigned short w0;
    struct Ov002W2 w2;
    struct Ov002W4 w4;
};

extern void func_ov002_021d8814(int player, int area, int copy);
extern void Ov002_FlipCardByEffect(int self, int b, int c, int d);

int Ov002_ResolveMalfunction(int self, struct Ov002Ent *ent) {
    Ov002Player *s = data_ov002_022cf08c.players;
    Ov002Slot *r;
    ent->w4.b1 = 1;
    ent->w4.b2 = ent->w4.b1;
    ent->w4.b3 = ent->w4.b2;
    r = &s[ent->w2.a & 1].slots[ent->w2.idx];
    if ((r->card.index * 2 + r->card.player) == ent->w4.val) {
        func_ov002_021d8814(ent->w2.a, ent->w2.idx, ent->w4.val);
        Ov002_FlipCardByEffect(self, ent->w2.a, ent->w2.idx, 0);    }
    return 0;
}
