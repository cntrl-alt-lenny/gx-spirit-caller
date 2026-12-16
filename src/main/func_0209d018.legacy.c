typedef struct Container { void *head; void *f04; } Container;
typedef struct { char pad[0x64]; unsigned int flag; } ctx_020919d8_t;
typedef struct {
    int *head;
    char pad04[0x18];
    unsigned int pos;
    unsigned int *dst;
    unsigned int remain;
    int dma;
    char pad2c[0xc];
    void (*callback)(void *);
    void *argument;
    char pad40[4];
    ctx_020919d8_t thread;
    char padac[0x60];
    Container queue;
    unsigned int flags;
} Core;

extern Core data_021a84c0;
extern void func_02093d44(int channel);
extern unsigned int func_020905dc(unsigned int mask);
extern unsigned int func_020905a8(unsigned int value);
extern unsigned int func_0209cd3c(void);
extern void func_0209d4ec(unsigned int value);
extern int OS_DisableIrq(void);
extern void OS_RestoreIrq(int saved);
extern void func_02091a0c(Container *c);
extern void func_020919d8(ctx_020919d8_t *ctx);
extern void func_0209d0f8(void);

void func_0209d018(void) {
    func_02093d44(data_021a84c0.dma);
    data_021a84c0.pos += 0x200;
    data_021a84c0.dst += 0x80;
    data_021a84c0.remain -= 0x200;
    if (data_021a84c0.remain == 0) {
        func_020905dc(0x80000);
        func_020905a8(0x80000);
        {
            Core *const core = &data_021a84c0;
            void (*callback)(void *);
            void *argument;
            int saved;
            func_0209d4ec(func_0209cd3c());
            *core->head = 0;
            callback = core->callback;
            argument = core->argument;
            saved = OS_DisableIrq();
            core->flags &= ~0x4c;
            func_02091a0c(&core->queue);
            if (core->flags & 0x10) {
                func_020919d8(&core->thread);
            }
            OS_RestoreIrq(saved);
            if (callback) {
                callback(argument);
            }
        }
    } else {
        func_0209d0f8();
    }
}
