#include "../game/ov002_effect.h"
#include "../game/ov002_chain.h"
#include "../game/ov002_leave_field.h"

static inline void Q_init(Ov002Effect *p, int a) {
    int *ip = (int *)p;
    ip[0] = 0;
    ip[1] = 0;
    ip[2] = 0;
    ip[3] = 0;
    ip[4] = 0;
    ip[5] = 0;
    p->player = (unsigned short)a;
}

int Ov002_RemoveOwnSlotFromPlay(int player, int slot, int flags) {
    Ov002Effect q;
    u32 mask = 1 << (slot + player * 16);
    Q_init(&q, player);
    return (mask & Ov002_MoveSlotsByEffect(&q, mask, REMOVED, flags)) != 0;
}
