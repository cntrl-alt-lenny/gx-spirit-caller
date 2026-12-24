#include "../game/match_record.h"

typedef struct {
    unsigned char active, mode, flag, pad;
    int value, count, state;
    unsigned long long start, tick;
} Timer;
extern Timer *data_0219dba4;
extern unsigned char data_0219dbac[];
/* The existing void definition drops the allocator result used here in r0. */
extern void *func_0204547c(int arg0, int arg1);
extern unsigned long long OS_GetTick(void);
int func_02051898(int mode, void *arg) {
    Timer *p = arg;
    if (DwcMatch_GetWork() == 0) return 1;
    if (p == 0) return 3;
    switch (mode) {
    case 0:
        if (DwcMatch_GetWork()->state == 0x13) return 1;
        if (p->active != 0 && p->mode <= 1) return 3;
        if (data_0219dba4 == 0) {
            data_0219dba4 = func_0204547c(4, 0x20);
            if (data_0219dba4 == 0) return 4;
        }
        data_0219dba4->active = p->active;
        data_0219dba4->mode = p->mode;
        data_0219dba4->flag = 0;
        data_0219dba4->pad = 0;
        data_0219dba4->value = p->value;
        data_0219dba4->count = 0;
        data_0219dba4->state = 0;
        data_0219dba4->start = OS_GetTick();
        data_0219dba4->tick = OS_GetTick();
        return 0;
    case 1:
        if (*(int *)p != 0) data_0219dbac[0] = 1;
        else data_0219dbac[0] = 0;
        data_0219dbac[1] = 0;
        return 0;
    default:
        return 2;
    }
}
