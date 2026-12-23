/* func_02090978: validate a1->f_4 against a0, then disable-irq (variant
 * selected by a3), clear the handle, fire an optional callback, and
 * restore-irq (matching variant).
 */

typedef struct {
    int f_0;
    unsigned short f_4;
} handle_t;

extern int func_020936e8(void);
extern void func_020936fc(int saved);
extern int OS_DisableIrq(void);
extern void OS_RestoreIrq(int mask);

int func_02090978(int a0, handle_t *a1, void (*a2)(void), int a3) {
    if (a0 != a1->f_4) {
        return -2;
    }
    int saved;
    if (a3 != 0) {
        saved = func_020936e8();
    } else {
        saved = OS_DisableIrq();
    }
    a1->f_4 = 0;
    if (a2 != 0) {
        a2();
    }
    a1->f_0 = 0;
    if (a3 != 0) {
        func_020936fc(saved);
    } else {
        OS_RestoreIrq(saved);
    }
    return 0;
}
