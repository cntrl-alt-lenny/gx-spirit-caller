extern int OS_DisableIrq(void); /* The IRQ primitive returns the saved mask in r0. */
extern void OS_RestoreIrq(int saved);
extern void func_0207af50(int a0);
extern int func_0209d664(void);
extern void func_020927e4(void *p, int size);
extern int func_0209dd80(void);
extern int func_0209f074(int a0);
extern int func_0209efe4(int a0);
typedef struct Callback Callback;
extern int func_0209ef3c(void (*callback)(Callback *));
extern void func_0207aa80(void *event);
extern int func_02079d90(void *event);
extern unsigned char *data_021a07ac;

int func_0207b544(void) {
    int irq = OS_DisableIrq();
    unsigned short *p;
    int result;
    if (data_021a07ac == 0) {
        OS_RestoreIrq(irq);
        return 1;
    }
    switch (*(unsigned int *)(data_021a07ac + 0x2260)) {
    case 13:
        OS_RestoreIrq(irq);
        return 2;
    case 1:
        OS_RestoreIrq(irq);
        return 0;
    case 6:
        func_0207af50(13);
        *(unsigned short *)(data_021a07ac + 0x2280) = 9;
        OS_RestoreIrq(irq);
        return 3;
    default:
        OS_RestoreIrq(irq);
        return 1;
    case 3:
    case 9:
    case 12:
        break;
    }
    if (data_021a07ac[0x226b] == 1) {
        func_0207af50(13);
        *(unsigned short *)(data_021a07ac + 0x2280) = 9;
    } else {
        p = (unsigned short *)func_0209d664();
        func_020927e4(p, 2);
        switch (*p) {
        case 0:
            result = func_0209dd80();
            if (result == 0) {
                func_0207af50(1);
                *(unsigned short *)(data_021a07ac + 0x2280) = 0;
                OS_RestoreIrq(irq);
                return 0;
            }
            break;
        case 1:
            result = func_0209f074((int)func_0207aa80);
            break;
        case 2:
            result = func_0209efe4((int)func_0207aa80);
            break;
        default:
            data_021a07ac[0x226b] = 1;
            result = func_0209ef3c((void (*)(Callback *))func_02079d90);
            break;
        }
        switch (result) {
        case 2:
            func_0207af50(13);
            *(unsigned short *)(data_021a07ac + 0x2280) = 9;
            break;
        case 8:
            OS_RestoreIrq(irq);
            return 4;
        case 3:
        default:
            func_0207af50(11);
            OS_RestoreIrq(irq);
            return 7;
        }
    }
    OS_RestoreIrq(irq);
    return 3;
}
