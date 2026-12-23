typedef struct {
    int *field_0;
    int field_4;
    volatile int field_8;
    int field_c;
    int field_10[2];
    int field_18;
} Resource;
extern Resource data_021a83e0;
/* The IRQ primitive returns the saved mask in r0. */
extern int OS_DisableIrq(void);
extern void OS_RestoreIrq(int unused0);
extern void func_020919a4(void *q);
extern void func_02093b08(void);

void func_0209c18c(int a0, int a1) {
    Resource *const p = &data_021a83e0;
    int saved = OS_DisableIrq();
    int owner = p->field_8;
    if (owner == a0) {
        if (p->field_18 != a1) {
            func_02093b08();
        }
    } else {
        if (p->field_8 != -3) {
            do {
                func_020919a4(p->field_10);
            } while (p->field_8 != -3);
        }
        p->field_8 = a0;
        p->field_18 = a1;
    }
    p->field_c++;
    *p->field_0 = 0;
    OS_RestoreIrq(saved);
}





