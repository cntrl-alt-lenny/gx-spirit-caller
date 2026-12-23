/* func_0209162c: IRQ-bracketed swap of `data_021a62f0[0xc]` with arg,
 * return previous value.
 *
 * Two callee-save (r4 = old, r5 = arg) + sub sp #4 alignment slot.
 */

extern int  OS_DisableIrq(void);
extern void OS_RestoreIrq(int mask);

typedef struct {
    char _pad[0xc];
    int  f_c;
} state_021a63d0_t;

extern state_021a63d0_t data_021a62f0;

int func_0209162c(int arg) {
    int saved = OS_DisableIrq();
    int old = data_021a62f0.f_c;
    data_021a62f0.f_c = arg;
    OS_RestoreIrq(saved);
    return old;
}
