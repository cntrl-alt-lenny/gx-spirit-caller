typedef struct {
    char pad[0x1f7c];
    unsigned :11;
    unsigned flag:1;
} State;

extern State data_ov000_021c7c8c;
extern int func_ov000_021aecf8(void);
extern int func_02008024(void);
extern void func_020057dc(void *arg);
extern void func_02020ff8(void);
extern int func_02008888(void);

int func_ov000_021b1d3c(void) {
    State *state = &data_ov000_021c7c8c;
    if (func_ov000_021aecf8())
        return 0;
    if (!func_02008024())
        func_020057dc((void *)func_02020ff8);
    state->flag = func_02008888();
    return 1;
}
