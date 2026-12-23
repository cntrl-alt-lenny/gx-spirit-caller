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
extern int data_021a62dc;
extern struct Scheduler data_021a62f0;
extern Thread **data_021a62e8;
extern void (*data_021a62e4)(Thread *, Thread *);
extern struct s_020919ac_node *func_020918c4(void);
extern int func_020921f0(Thread *);
extern void func_0209223c(Thread *);
/* The assembly returns the processor mode in r0, consumed here. */
extern int func_02093714(void);
void func_02091ea0(void) {
    struct Scheduler *s;
    Thread *old;
    Thread *next;
    if (data_021a62dc != 0) return;
    s = &data_021a62f0;
    if (s->disabled != 0 || func_02093714() == 0x12) {
        s->pending = 1;
        return;
    }
    old = *data_021a62e8;
    next = func_020918c4();
    if (old == next) return;
    if (next == 0) return;
    if (old->flag != 2 && func_020921f0(old) != 0) return;
    if (data_021a62e4 != 0) data_021a62e4(old, next);
    if (s->callback != 0) s->callback(old, next);
    data_021a62f0.current = next;
    func_0209223c(next);
}

