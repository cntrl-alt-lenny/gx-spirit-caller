#include <nitro/os_irq.h>
#include <nitro/os_sync.h>

typedef struct MbTask Node;
struct MbTask {
    Node *next;
    unsigned int active : 1;
    unsigned int priority : 31;
    int (*run)(Node *task);
    void (*done)(Node *task);
};
typedef struct {
    char _pad[0x64];
    unsigned int flag;
} ctx_020919d8_t;
typedef struct {
    char pad[0xc0];
    Node *volatile head;
    Node sentinel;
} Context;
extern Context *gMbTaskWorker;
extern int Mb_HasTaskWorker(void);
extern void OS_HaltForever(void);

void Mb_QueueTask(Node *node, int (*run)(Node *task), void (*done)(Node *task),
    unsigned int priority) {
    Context *ctx = gMbTaskWorker;
    int saved;
    Node *cur;
    Node *next;
    unsigned int current;
    if (!Mb_HasTaskWorker()) OS_HaltForever();
    if (node->active) OS_HaltForever();
    if (priority > 31) {
        current = OS_GetThreadPriority(ctx);
        if (priority == 32) priority = current ? current - 1 : 0;
        else if (priority == 33) priority = current < 31 ? current + 1 : 31;
        else if (priority == 34) priority = current;
        else priority = 31;
    }
    saved = OS_DisableIrq();
    node->active = 1;
    node->priority = priority;
    node->run = run;
    node->done = done;
    if (ctx->head == 0) {
        if (node == &ctx->sentinel) gMbTaskWorker = 0;
        ctx->head = node;
        OS_WakeupThreadDirect((ctx_020919d8_t *)ctx);
    } else {
        cur = ctx->head;
        if (node == &ctx->sentinel) {
            while (cur->next) cur = cur->next;
            cur->next = node;
            gMbTaskWorker = 0;
        } else {
            if (cur->priority > priority) {
                ctx->head = node;
                node->next = cur;
            } else {
                while ((next = cur->next) != 0 && next->priority <= priority) cur = next;
                node->next = next;
                cur->next = node;
            }
        }
    }
    OS_RestoreIrq(saved);
}

