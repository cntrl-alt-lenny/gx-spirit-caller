struct s338f8 {
    char _pad[0xeac];
    int flag_eac;
};

struct Timer {
    unsigned int low;
    unsigned int high;
    int unk8;
    int unkc;
};

struct TimerState {
    char _pad[0xf0c];
    struct Timer timer;
};

extern int func_020338a8(struct s338f8 *p);
extern unsigned long long OS_GetTick(void);

/* Note the present time and two values, unless func_020338a8 refuses. */
void func_020339f8(struct TimerState *p, int a, int b) {
    struct Timer *timer;
    unsigned long long time;

    if (func_020338a8((struct s338f8 *)p) != 0) return;
    timer = &p->timer;
    time = OS_GetTick();
    p->timer.low = (unsigned int)time;
    timer->high = (unsigned int)(time >> 32);
    timer->unk8 = a;
    timer->unkc = b;
}
