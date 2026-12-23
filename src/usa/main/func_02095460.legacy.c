/* func_02095460: IRQ-bracketed wrap-aware "arg <= data_021a6670"
 * comparison. Returns 1 if the (signed) difference (arg - data)
 * is <= 0 — i.e. arg is at or older than the stored counter when
 * accounting for 32-bit wrap.
 *
 * The asm picks the smaller-magnitude diff (whichever subtraction
 * doesn't overflow into the high half) and tests against
 * 0x80000000 — the canonical wrap-aware comparison shape.
 */

extern int  OS_DisableIrq(void);
extern void OS_RestoreIrq(int mask);
extern unsigned int data_021a6670;

int func_02095460(unsigned int arg) {
    int saved = OS_DisableIrq();
    unsigned int v;
    if (arg > data_021a6670) {
        if ((arg - data_021a6670) < 0x80000000u) v = 0;
        else v = 1;
    } else {
        if ((data_021a6670 - arg) < 0x80000000u) v = 1;
        else v = 0;
    }
    OS_RestoreIrq(saved);
    return v;
}
