extern int OS_DisableIrq(void);
extern void OS_RestoreIrq(int state);
extern void func_020919a4(void *queue);

typedef struct {
    int *head;
    char pad[0x10c - 4];
    int queue[2];
    unsigned int flags;
} Core;

extern Core data_021a83e0;

int func_0209bf40(void) {
    Core *const p = &data_021a83e0;
    int irq = OS_DisableIrq();
    if (p->flags & 4) {
        do {
            func_020919a4(p->queue);
        } while (p->flags & 4);
    }
    OS_RestoreIrq(irq);
    if (*p->head == 0) {
        return 1;
    }
    return 0;
}
