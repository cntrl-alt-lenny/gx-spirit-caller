typedef struct {
    char pad[0x168];
    unsigned int page;
} PageState;
typedef struct {
    char pad[0x3c];
    int pendingPage;
    unsigned int pendingMode;
} GlobalState;
extern PageState data_ov013_021cbc3c;
extern GlobalState data_021040ac;
/* The raw branch targets this address and supplies only r0. */
extern void func_ov000_021b2198(int);
extern int func_02018b48(void);
extern void func_02018e88(int, int, int);
extern void func_02019160(int);
extern unsigned func_ov000_021ae4ac(void);
extern void Ov013_InitGraphics(void);
int func_ov013_021cb674(void) {
    PageState *state = &data_ov013_021cbc3c;
    func_ov000_021b2198(0);
    data_021040ac.pendingPage = 0;
    data_021040ac.pendingMode = 0;
    if (func_02018b48() == 4) {
        func_02018e88(0, 0xd8000, 0xe4000);
        func_02019160(2);
    } else if (func_ov000_021ae4ac() != 0) {
        data_021040ac.pendingPage = ((state->page << 11) >> 29) + 1;
        data_021040ac.pendingMode = func_ov000_021ae4ac();
    }
    Ov013_InitGraphics();
    return 1;
}
