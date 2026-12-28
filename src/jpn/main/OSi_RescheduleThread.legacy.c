struct s_020919ac_node {
    char pad[0x64];
    int flag;
    struct s_020919ac_node *next;
};

typedef struct s_020919ac_node Thread;
struct Scheduler {
    unsigned short pending;
    unsigned short disabled;
    Thread *current;
    Thread *first;
    void (*callback)(Thread *, Thread *);
};
extern int gOsSchedulerLockCount;
extern struct Scheduler gOsThreadInfo;
extern Thread **gOsCurrentThreadPtr;
extern void (*gOsSwitchThreadCallback)(Thread *, Thread *);
extern struct s_020919ac_node * OS_SelectThread(void);
extern int OS_SaveContext(Thread *);
extern void OS_LoadContext(Thread *);

extern int OS_GetProcMode(void);

void OSi_RescheduleThread(void) {
    struct Scheduler *s;
    Thread *old;
    Thread *next;

    if (gOsSchedulerLockCount != 0) {
        return;
    }
    s = &gOsThreadInfo;
    if (s->disabled != 0 || OS_GetProcMode() == 0x12) {
        s->pending = 1;
        return;
    }
    old = *gOsCurrentThreadPtr;
    next = OS_SelectThread();
    if (old == next) {
        return;
    }
    if (next == 0) {
        return;
    }
    if (old->flag != 2 && OS_SaveContext(old) != 0) {
        return;
    }
    if (gOsSwitchThreadCallback != 0) {
        gOsSwitchThreadCallback(old, next);
    }
    if (s->callback != 0) {
        s->callback(old, next);
    }
    gOsThreadInfo.current = next;
    OS_LoadContext(next);
}
