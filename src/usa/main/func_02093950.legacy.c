extern int OS_DisableIrq(void);
extern void OS_RestoreIrq(int);
extern unsigned int func_02093948(unsigned int);
extern unsigned int data_021a6618;
extern unsigned short data_021a661c[];
void func_02093950(unsigned int mask, unsigned int owner) {
    unsigned int active;
    int saved;
    saved = OS_DisableIrq();
    active = mask & data_021a6618 & 0x1ff;
    for (;;) {
        int index = 31 - func_02093948(active);
        unsigned int inverse;
        if (index < 0) break;
        inverse = ~(1U << index);
        active &= inverse;
        if (owner == data_021a661c[index]) {
            data_021a661c[index] = 0;
            data_021a6618 &= inverse;
        }
    }
    OS_RestoreIrq(saved);
}
