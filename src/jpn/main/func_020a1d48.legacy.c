/* func_020a1d48: IRQ-bracketed store of arg to (data->p + 0x1000)->f_4e4. */

extern int  OS_DisableIrq(void);
extern void OS_RestoreIrq(int mask);

typedef struct {
    char _pad[0x14e4];
    void *f_14e4;
} state_021a98fc_inner_t;

extern state_021a98fc_inner_t *data_021a981c;

void func_020a1d48(void *arg) {
    int saved = OS_DisableIrq();
    data_021a981c->f_14e4 = arg;
    OS_RestoreIrq(saved);
}
