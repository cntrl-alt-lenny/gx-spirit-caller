/* func_0207b510: IRQ-bracketed null-checked load — return
 * `data->p ? data->p->f_2260 : 0` (offset = 0x2000 + 0x260).
 */

extern int  OS_DisableIrq(void);
extern void OS_RestoreIrq(int mask);

typedef struct {
    char _pad[0x2260];
    int  f_2260;
} state_021a088c_inner_t;

extern state_021a088c_inner_t *data_021a07ac;

int func_0207b510(void) {
    int saved = OS_DisableIrq();
    int v = 0;
    state_021a088c_inner_t *p = data_021a07ac;
    if (p) {
        v = p->f_2260;
    }
    OS_RestoreIrq(saved);
    return v;
}
