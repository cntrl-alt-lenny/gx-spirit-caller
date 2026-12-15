extern int func_02018f80(void);
extern int func_02018f90(void);
extern unsigned int func_020195ec(void);
/* The final branch targets 0x021b3130 and passes four words. */
extern int func_ov000_021b3130(int a, int b, unsigned int c, unsigned int d);
struct State { int result; int pad[4]; unsigned int flags : 8; unsigned int rest : 24; };
void func_0201c1e0(struct State *state) {
    unsigned int kind = state->flags;
    unsigned int mode = func_020195ec();
    int a = func_02018f80();
    int b = func_02018f90();
    state->result = func_ov000_021b3130(a, b, kind, mode + 2);
}
