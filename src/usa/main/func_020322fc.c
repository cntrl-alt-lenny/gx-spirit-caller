/* func_020322fc: IRQ-bracketed global u32 getter — `return *data_0219b1d4`. */

extern int  OS_DisableIrq(void);
extern void OS_RestoreIrq(int mask);
extern int  data_0219b1d4;

int func_020322fc(void) {
    int saved = OS_DisableIrq();
    int v = data_0219b1d4;
    OS_RestoreIrq(saved);
    return v;
}
