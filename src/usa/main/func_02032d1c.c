typedef unsigned long long u64;
struct Tail { u64 time; int b; int a; };
struct Obj { char pad[0xea8]; unsigned int interval; unsigned int flags; };
extern int func_02046a74(void);
extern u64 OS_GetTick(void);
extern u64 _ll_udiv(u64, u64);
/* The thunk's current void declaration loses the underlying integer return
 * from func_020469b0, which this caller consumes. */
extern int func_02033808(void *p);
typedef struct { char pad[0xe98]; unsigned int count; } obj_020339d4_t;
extern void func_02033984(obj_020339d4_t *o, unsigned int mask, int a, int b);
void func_02032d1c(struct Obj *p) {
    struct Tail *q = (struct Tail *)((char *)p + 0xf0c);
    u64 elapsed;
    int enabled = (p->flags & 0x2000) ? 1 : 0;
    if (enabled == 0) return;
    if (func_02046a74() <= 1) return;
    if (p->interval == 0) return;
    if (q->b == 0 || q->a == 0) return;
    elapsed = OS_GetTick() - q->time;
    elapsed = _ll_udiv(elapsed << 6, 0x82ea) << 2;
    if (elapsed < p->interval) return;
    func_02033984((obj_020339d4_t *)p, func_02033808(p), q->a, q->b);
    q->time = OS_GetTick();
}
