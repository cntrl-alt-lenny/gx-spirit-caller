/* func_0206e1b0: critsec — save-state + helper + restore-state. */

typedef struct { int f0; int f4; } pair_0206e224_t;
extern pair_0206e224_t data_0219ee54;

extern int  OS_DisableIrq(void);
extern void OS_RestoreIrq(int saved);
extern int  func_0206ee98(void *p);

int func_0206e1b0(void *p) {
    int saved, s0, s4, r;
    saved = OS_DisableIrq();
    s0 = data_0219ee54.f0;
    s4 = data_0219ee54.f4;
    data_0219ee54.f0 = 0;
    data_0219ee54.f4 = 0;
    r = func_0206ee98(p);
    data_0219ee54.f0 = s0;
    data_0219ee54.f4 = s4;
    OS_RestoreIrq(saved);
    return r;
}
