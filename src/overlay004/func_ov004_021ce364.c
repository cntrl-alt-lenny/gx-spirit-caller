#include "game/ov004_core.h"

extern int func_02052cdc(void *a, void *b);
/* The existing void definition omits the pointer passed by this caller. */
extern int func_02053170();
extern void func_02094688(const void *src, void *dst, unsigned size);
int func_ov004_021ce364(Ov004Record *p) {
    int i;
    Ov004Scene *base = &data_ov004_0220b500;
    Ov004Record *q = data_ov004_0220b500.records;

    int best;
    unsigned min;
    for (i = 0; i < 60; i++, q++) {
        if (func_02052cdc(p, q)) {
            p->wins = base->records[i].wins;
            p->losses = base->records[i].losses;
            p->draws = base->records[i].draws;
            p->unk4c = base->records[i].unk4c;
            func_02094688(p, &base->records[i], 0x54);
            return i;
        }
    }
    q = base->records;
    for (i = 0; i < 60; i++, q++) {
        if (!func_02053170(q)) break;
    }
    if (i < 60) {
        p->active = 1;
        func_02094688(p, &base->records[i], 0x54);
        return i;
    }
    best = -1;
    min = 0xffffffff;
    for (i = 0; i < 60; i++) {
        unsigned value = base->records[i].time;
        if (value < min) {
            best = i;
            min = value;
        }
    }
    p->active = 1;
    func_02094688(p, &base->records[best], 0x54);
    return best;
}
