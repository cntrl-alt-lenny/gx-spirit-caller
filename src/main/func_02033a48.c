#include <nitro/os_time.h>

struct s338f8 {
    char _pad[0xeb4];
    int flag_eb4;
};

struct Timer {
    unsigned int low;
    unsigned int high;
    int unk8;
    int unkc;
};

struct TimerState {
    char _pad[0xf14];
    struct Timer timer;
};

extern int func_020338f8(struct s338f8 *p);

/* Note the present time and two values, unless func_020338f8 refuses. */
void func_02033a48(struct TimerState *p, int a, int b) {
    struct Timer *timer;
    unsigned long long time;

    if (func_020338f8((struct s338f8 *)p) != 0) return;
    timer = &p->timer;
    time = OS_GetTick();
    p->timer.low = (unsigned int)time;
    timer->high = (unsigned int)(time >> 32);
    timer->unk8 = a;
    timer->unkc = b;
}
