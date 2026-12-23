extern int func_02018f4c(void);
extern int func_02018f5c(void);
extern unsigned int func_020195b8(void);
extern void *func_ov000_021b3044(int a, int b, int c, int d);
struct State { void *result; int pad[4]; unsigned int flags : 8; unsigned int rest : 24; };
void func_0201c18c(struct State *state) {
    unsigned int kind = state->flags;
    unsigned int mode = func_020195b8();
    int a = func_02018f4c();
    int b = func_02018f5c();
    state->result = func_ov000_021b3044(a, b, kind, mode + 2);
}
