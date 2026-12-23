typedef struct { unsigned short type, val; } evt_c9f0_t;
typedef struct { char pad[0x24]; int f24; } State;
extern State data_021a07b0;
extern char data_021a07b4[], data_021a07bc[];
/* The IRQ assembly returns the prior mask in r0. */
extern int OS_DisableIrq(void);
extern void OS_RestoreIrq(int unused0);
extern void *func_0207b450(void);
extern void func_020926d0(char *self);
extern void func_02092660(void *self);
extern void func_020919a4(void *q);
extern void func_0207c908(evt_c9f0_t *e);
extern void func_02094688(const void *src, void *dst, unsigned int size);
extern int func_0209f62c(void (*cb)(evt_c9f0_t *), const void *address, void *buffer, unsigned int size);

int func_0207c95c(const void *address, const void *src, int size) {
    int irq;
    unsigned char *b;
    irq = OS_DisableIrq();
    if (func_0207b450() == 0) {
        OS_RestoreIrq(irq);
        return -1;
    }
    func_020926d0(data_021a07bc);
    b = func_0207b450();
    if (b == 0) {
        func_02092660(data_021a07bc);
        OS_RestoreIrq(irq);
        return -1;
    }
    if (*(int *)(b + 0x2260) != 9 || b[0x226b] == 1) {
        func_02092660(data_021a07bc);
        OS_RestoreIrq(irq);
        return -4;
    }
    func_02094688(src, b + 0xf00, size);
    switch (func_0209f62c(func_0207c908, address, b + 0xf00, (unsigned short)size)) {
    case 0: case 1: case 3: case 4: case 5: case 6: case 7: case 8:
    default:
        func_02092660(data_021a07bc);
        OS_RestoreIrq(irq);
        return -5;
    case 2: break;
    }
    func_020919a4(data_021a07b4);
    switch (data_021a07b0.f24) {
    case 0: break;
    case 1:
    default:
        func_02092660(data_021a07bc);
        OS_RestoreIrq(irq);
        return -5;
    }
    func_02092660(data_021a07bc);
    OS_RestoreIrq(irq);
    return size;
}
