typedef struct {
    char pad[0x1f7c];
    unsigned :11;
    unsigned flag:1;
} State;

extern State data_ov000_021c7bac;
extern int func_ov000_021aec0c(void);
extern int func_02008008(void);
extern void func_020057c0(void *arg);
extern void func_02020fa4(void);
extern int func_0200886c(void);

int func_ov000_021b1c50(void) {
    State *state = &data_ov000_021c7bac;
    if (func_ov000_021aec0c())
        return 0;
    if (!func_02008008())
        func_020057c0((void *)func_02020fa4);
    state->flag = func_0200886c();
    return 1;
}
