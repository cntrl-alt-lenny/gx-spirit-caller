struct State {
    char pad[0xf60];
    char *text;
};

struct Context {
    char pad[0x1000];
    struct State state;
};

struct TaskArgs {
    int index;
    int flag;
};

extern struct State data_ov000_021c8bac;
extern struct Context data_ov000_021c7bac;
extern void Task_InvokeLocked(void *p);
extern char *func_ov000_021b3208(int index);
extern char *func_ov000_021b1d54(char *text);
extern void func_ov000_021adc64(char *arg, int flag);

int func_ov000_021b1f88(struct TaskArgs *args) {
    struct Context *ctx = &data_ov000_021c7bac;

    if (data_ov000_021c8bac.text) {
        Task_InvokeLocked(ctx->state.text);
    }
    if (args->index == -1) {
        ctx->state.text = 0;
    } else {
        ctx->state.text = func_ov000_021b1d54(func_ov000_021b3208(args->index));
    }
    func_ov000_021adc64(ctx->state.text, args->flag);
    return 1;
}
