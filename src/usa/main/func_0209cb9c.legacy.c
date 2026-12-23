typedef struct Container { void *head; void *f04; } Container;
typedef struct { char pad[0x64]; unsigned int flag; } ctx_020919d8_t;
typedef struct {
    int *head;
    char pad04[0x34];
    void (*callback)(void *);
    void *argument;


    char pad40[4];
    ctx_020919d8_t thread;
    char padac[0x60];
    Container queue;
    unsigned int flags;
} Core;
extern Core data_021a83e0;
extern char data_021a8a20[];
extern int func_0209d0fc(char *arg0);
extern unsigned int func_0209cc48(void);
extern void func_0209d3f8(unsigned int value);
extern int OS_DisableIrq(void);
extern void OS_RestoreIrq(int saved);
extern void func_02091924(Container *c);
extern void func_020918f0(ctx_020919d8_t *ctx);
void func_0209cb9c(void) {
    char *request = data_021a8a20;




    if (func_0209d0fc(request)) {
        (*(void (**)(char *))request)(request);
    }
    {
    Core *const core = &data_021a83e0;
    void (*callback)(void *);
    void *argument;
    int saved;
    func_0209d3f8(func_0209cc48());
    *core->head = 0;
    callback = core->callback;
    argument = core->argument;
    saved = OS_DisableIrq();
    core->flags &= ~0x4c;
    func_02091924(&core->queue);
    if (core->flags & 0x10) func_020918f0(&core->thread);
    OS_RestoreIrq(saved);
    if (callback) callback(argument);
    }
}





