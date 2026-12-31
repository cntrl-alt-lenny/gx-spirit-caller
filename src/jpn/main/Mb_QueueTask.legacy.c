#include "../game/download_play.h"
#include <nitro/os_irq.h>
#include <nitro/os_sync.h>

extern int Mb_HasTaskWorker(void);
extern void OS_HaltForever(void);

void Mb_QueueTask(MbTask *node, int (*run)(MbTask *task), void (*done)(MbTask *task),
    unsigned int priority) {
    MbWorker *ctx = gMbTaskWorker;
    int saved;
    MbTask *cur;
    MbTask *next;
    unsigned int current;
    if (!Mb_HasTaskWorker()) {
        OS_HaltForever();
    }
    if (node->isQueued) {
        OS_HaltForever();
    }
    if (priority > 31) {
        current = OS_GetThreadPriority((struct OSThread *)ctx->thread);
        if (priority == 32) {
            priority = current ? current - 1 : 0;
        } else if (priority == 33) {
            priority = current < 31 ? current + 1 : 31;
        } else if (priority == 34) {
            priority = current;
        } else {
            priority = 31;
        }
    }
    saved = OS_DisableIrq();
    node->isQueued = 1;
    node->priority = priority;
    node->run = run;
    node->done = done;
    if (ctx->head == 0) {
        if (node == &ctx->lastTask) {
            gMbTaskWorker = 0;
        }
        ctx->head = node;
        OS_WakeupThreadDirect(ctx->thread);
    } else {
        cur = ctx->head;
        if (node == &ctx->lastTask) {
            while (cur->next) {
                cur = cur->next;
            }
            cur->next = node;
            gMbTaskWorker = 0;
        } else {
            if (cur->priority > priority) {
                ctx->head = node;
                node->next = cur;
            } else {
                while ((next = cur->next) != 0 && next->priority <= priority) {
                    cur = next;
                }
                node->next = next;
                cur->next = node;
            }
        }
    }
    OS_RestoreIrq(saved);
}

