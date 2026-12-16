struct Stack {
    void *data;
    int count;
    int capacity;
};

struct Context {
    struct Stack entries;
    struct Stack indices;
    char pad18[0x14];
    unsigned ready : 1;
    unsigned rest : 31;
};

extern void Task_InvokeLocked(void *p);
/* This caller passes a byte size and uses the returned buffer. */
extern void *Task_PostLocked(int size, int align, int flags);
extern void Fill32(unsigned int value, void *dest, int size_bytes);

void func_ov000_021b4cdc(struct Context *ctx) {
    if (ctx->indices.data != 0) {
        Task_InvokeLocked(ctx->indices.data);
        ctx->indices.data = 0;
    }
    ctx->indices.data = Task_PostLocked(0x100, 4, 0);
    ctx->indices.capacity = 0x40;
    ctx->indices.count = 0;
    if (ctx->indices.data != 0) {
        Fill32(0, ctx->indices.data, ctx->indices.capacity * 4);
        ctx->indices.count = 0;
    }

    if (ctx->entries.data != 0) {
        Task_InvokeLocked(ctx->entries.data);
        ctx->entries.data = 0;
    }
    ctx->entries.data = Task_PostLocked(0x1800, 4, 0);
    ctx->entries.capacity = 0x200;
    ctx->entries.count = 0;
    if (ctx->entries.data != 0) {
        Fill32(0, ctx->entries.data, ctx->entries.capacity * 12);
        ctx->entries.count = 0;
    }

    ctx->ready = 1;
}
