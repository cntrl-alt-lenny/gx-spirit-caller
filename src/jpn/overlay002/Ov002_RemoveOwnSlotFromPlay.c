#include "../game/ov002_chain.h"
#include "../game/ov002_leave_field.h"

struct QB {
    unsigned short h0;
    unsigned short bit : 1;
};

struct Q {
    struct QB b;
    int w4;
    int w8;
    int wc;
    int w10;
    int w14;
};

static inline void Q_init(struct Q *p, int a) {
    int *ip = (int *)p;
    ip[0] = 0;
    ip[1] = 0;
    ip[2] = 0;
    ip[3] = 0;
    ip[4] = 0;
    ip[5] = 0;
    p->b.bit = (unsigned short)a;
}

int Ov002_RemoveOwnSlotFromPlay(int player, int slot, int flags) {
    struct Q q;
    u32 mask = 1 << (slot + player * 16);
    Q_init(&q, player);
    return (mask & Ov002_MoveSlotsByEffect((Ov002Effect *)&q, mask, REMOVED, flags)) != 0;
}
