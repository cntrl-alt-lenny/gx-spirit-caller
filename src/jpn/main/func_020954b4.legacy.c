/* func_020954b4: IRQ-bracketed conditional global load — return
 * `data_021a6674 ? data_021a668c : data_021a6670`.
 *
 * Predicated load form (≤2 ops per branch, well within C-1
 * threshold). Style A epilogue.
 */

extern int OS_DisableIrq(void);
extern void OS_RestoreIrq(int mask);

extern void *data_021a6674;
extern int   data_021a6670;
extern int   data_021a668c;

int func_020954b4(void) {
    int saved = OS_DisableIrq();
    int v = data_021a6674 == 0 ? data_021a6670 : data_021a668c;
    OS_RestoreIrq(saved);
    return v;
}
