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

extern struct State data_ov000_021c8c8c;
extern struct Context data_ov000_021c7c8c;
extern void Task_InvokeLocked(void *p);
extern char *func_ov000_021b32f4(int index);
extern char *func_ov000_021b1e40(char *text);
extern void func_ov000_021add44(int arg, int flag);

int func_ov000_021b2074(struct TaskArgs *args) {
    struct Context *ctx = &data_ov000_021c7c8c;

    if (data_ov000_021c8c8c.text) {
        Task_InvokeLocked(ctx->state.text);
    }
    if (args->index == -1) {
        ctx->state.text = 0;
    } else {
        ctx->state.text = func_ov000_021b1e40(func_ov000_021b32f4(args->index));
    }
    func_ov000_021add44((int)ctx->state.text, args->flag);
    return 1;
}
