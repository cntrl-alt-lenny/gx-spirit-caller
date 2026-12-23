extern int OS_DisableIrq(void);
extern void OS_RestoreIrq(int mask);
extern void func_0207b148(void);
extern void func_0207cc94(void);
extern unsigned int func_02093100(void);
extern void func_02093110(void);
extern unsigned int func_02093534(void);
extern void func_02093544(void);
extern void func_02093524(int *p);
extern char *data_021a07ac;

int func_0207c198(void *buffer, unsigned int size) {
    int saved = OS_DisableIrq();
    if (data_021a07ac != 0) {
        OS_RestoreIrq(saved);
        return 1;
    }
    if (buffer == 0) {
        OS_RestoreIrq(saved);
        return 1;
    }
    if ((unsigned int)buffer & 0x1f) {
        OS_RestoreIrq(saved);
        return 1;
    }
    if (size < 0x2300) {
        OS_RestoreIrq(saved);
        return 6;
    }
    data_021a07ac = buffer;
    *(int *)(data_021a07ac + 0x2260) = 1;
    *(unsigned short *)(data_021a07ac + 0x2280) = 0;
    *(unsigned short *)(data_021a07ac + 0x2268) = 0;
    *(unsigned char *)(data_021a07ac + 0x226a) = 0;
    *(unsigned char *)(data_021a07ac + 0x226b) = 0;
    *(unsigned short *)(data_021a07ac + 0x2282) = 0;
    *(unsigned short *)(data_021a07ac + 0x22f8) = 0;
    func_0207b148();
    func_0207cc94();
    if (func_02093100() == 0) func_02093110();
    if (func_02093534() == 0) func_02093544();
    func_02093524((int *)(data_021a07ac + 0x22cc));
    OS_RestoreIrq(saved);
    return 0;
}
