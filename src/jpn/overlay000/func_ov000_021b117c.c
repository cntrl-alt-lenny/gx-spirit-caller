struct State {
    unsigned char pad[0xfa0];
    void *task;
};

struct Context {
    unsigned char pad[0x1f54];
    void *task;
};

extern struct State data_ov000_021c8b60;
extern struct Context data_ov000_021c7bac;
extern void Task_InvokeLocked(void *p);

void func_ov000_021b117c(void) {
    struct Context *ctx = &data_ov000_021c7bac;

    if (data_ov000_021c8b60.task == 0) return;
    Task_InvokeLocked(ctx->task);
    ctx->task = 0;
}
