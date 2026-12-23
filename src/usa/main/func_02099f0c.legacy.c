extern int OS_DisableIrq(void);
extern void OS_RestoreIrq(int state);
extern int func_02096264(int a, int b, int c);

struct State {
    void (*callback)(int, int, int);
    unsigned char pad4[0x30];
    unsigned short flags;
    unsigned short active;
};
extern struct State data_021a82b4;

void func_02099f0c(void) {
    int state = OS_DisableIrq();
    int ok = func_02096264(6, 0x03000200, 0) >= 0;
    if (!ok) {
        OS_RestoreIrq(state);
        data_021a82b4.flags |= 4;
        if (data_021a82b4.callback != 0)
            data_021a82b4.callback(2, 4, 0);
        return;
    }
    data_021a82b4.active |= 4;
    ((unsigned short *)&data_021a82b4)[26] &= ~4;
    OS_RestoreIrq(state);
}
