#include <nitro/os_irq.h>

typedef struct Task Task;
struct Task {
    Task *next;
    unsigned int flags;
    void (*run)(Task *);
    void (*done)(Task *);
};
typedef struct {
    char pad[0xc0];
    Task * volatile head;
    Task sentinel;
} Context;
extern int OS_GetThreadPriority(void *p);
extern int OS_SetThreadPriority(char *thread, void *priority);
extern void OS_SleepThread(void *q);
extern void OS_ExitThread(void);
void func_020a591c(Context *ctx) {
    Task *task;
    int saved;
    int saved2;
    void (*done)(Task *);
    unsigned int current;
    unsigned int desired;

    for (;;) {
        saved = OS_DisableIrq();
        while (ctx->head == 0) {
            OS_SetThreadPriority((char *)ctx, 0);
            OS_SleepThread(0);
        }
        task = ctx->head;
        ctx->head = ctx->head->next;
        OS_SetThreadPriority((char *)ctx, (void *)(task->flags >> 1));
        OS_RestoreIrq(saved);
        if (task->run != 0) task->run(task);
        saved2 = OS_DisableIrq();
        done = task->done;
        current = OS_GetThreadPriority(ctx);
        if (ctx->head == 0) desired = 0;
        else if (current < (ctx->head->flags >> 1)) desired = ctx->head->flags >> 1;
        else desired = current;
        if (desired != current) OS_SetThreadPriority((char *)ctx, (void *)desired);
        task->next = 0;
        task->flags &= ~1u;
        if (done != 0) done(task);
        if (task == &ctx->sentinel) break;
        OS_RestoreIrq(saved2);
    }
    OS_ExitThread();
}


