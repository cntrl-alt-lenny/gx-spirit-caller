/* func_0207cf28: IRQ-bracketed guarded call. DisableIrq first (saved in a
 * callee reg, calls follow). result=0; if base!=0 && base->f2260==9 ->
 * result=func_0207ce50(). Style A epilogue with sub-sp, push {r4,r5,lr}
 * -> `.legacy.c` (mwcc 1.2/sp2p3). */

typedef struct {
    char _pad[0x2260];
    int  f2260;                  /* +0x2260 */
} ctx_cf28_t;

extern int  OS_DisableIrq(void);
extern void OS_RestoreIrq(int saved);
extern ctx_cf28_t *func_0207b538(void);
extern int  func_0207ce50(void);

int func_0207cf28(void) {
    int         saved = OS_DisableIrq();
    ctx_cf28_t *base = func_0207b538();
    int         result = 0;
    if (base != 0 && base->f2260 == 9) {
        result = func_0207ce50();
    }
    OS_RestoreIrq(saved);
    return result;
}
