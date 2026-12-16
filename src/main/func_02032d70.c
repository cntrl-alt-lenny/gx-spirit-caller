typedef unsigned long long u64;
struct Tail { u64 time; int b; int a; };
struct Obj { char pad[0xeb0]; unsigned int interval; unsigned int flags; };
extern int func_02046ae0(void);
extern u64 func_020930b0(void);
extern u64 func_020b3808(u64, u64);
/* The thunk's current void declaration loses the underlying integer return
 * from func_02046a1c, which this caller consumes. */
extern int func_02033858(void *p);
typedef struct { char pad[0xea0]; unsigned int count; } obj_020339d4_t;
extern void func_020339d4(obj_020339d4_t *o, unsigned int mask, int a, int b);
void func_02032d70(struct Obj *p) {
    struct Tail *q = (struct Tail *)((char *)p + 0xf14);
    u64 elapsed;
    int enabled = (p->flags & 0x2000) ? 1 : 0;
    if (enabled == 0) return;
    if (func_02046ae0() <= 1) return;
    if (p->interval == 0) return;
    if (q->b == 0 || q->a == 0) return;
    elapsed = func_020930b0() - q->time;
    elapsed = func_020b3808(elapsed << 6, 0x82ea) << 2;
    if (elapsed < p->interval) return;
    func_020339d4((obj_020339d4_t *)p, func_02033858(p), q->a, q->b);
    q->time = func_020930b0();
}
