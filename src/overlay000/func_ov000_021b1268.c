struct State {
    unsigned char pad[0xfa0];
    void *task;
};

struct Context {
    unsigned char pad[0x1f54];
    void *task;
};

extern struct State data_ov000_021c8c40;
extern struct Context data_ov000_021c7c8c;
extern void Task_InvokeLocked(void *p);

void func_ov000_021b1268(void) {
    struct Context *ctx = &data_ov000_021c7c8c;

    if (data_ov000_021c8c40.task == 0) return;
    Task_InvokeLocked(ctx->task);
    ctx->task = 0;
}
