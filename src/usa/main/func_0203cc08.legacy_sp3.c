extern int OS_DisableIrq(void);
extern void OS_RestoreIrq(int saved);
extern unsigned int func_0203c838(void);
extern int func_0203ebcc(void);
extern int func_0203eaf8(void);
extern void func_0203c84c(int a);
extern int func_0203da90(void);
extern int func_0203e2a0(void);
extern int func_0203f044(void);
extern int func_0203de30(void);
extern int func_0203c6e0(void);
extern void func_0203c780(void);

int func_0203cc08(void) {
    unsigned int state;
    int saved;
    int r;

    state = func_0203c838();
    if (state == 1) {
        state = func_0203ebcc();
    } else if (state < 7) {
        saved = OS_DisableIrq();
        state = func_0203eaf8();
        func_0203c84c(state);
        OS_RestoreIrq(saved);
    } else if (state < 9) {
        state = func_0203da90();
    } else if (state < 10) {
        state = func_0203e2a0();
    } else if (state < 0x10) {
        state = func_0203f044();
    } else if (state == 0x11) {
        state = func_0203de30();
    }
    func_0203c84c(state);
    if (state == 0x10) {
        r = func_0203c6e0();
        func_0203c780();
        return r;
    }
    if (state != 0x12) {
        return 0;
    }
    func_0203c780();
    return -1;
}
