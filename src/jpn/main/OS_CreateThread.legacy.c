#include "../game/thread_ops.h"
#include <nitro/mi.h>
#include <nitro/os_irq.h>
#include <nitro/os_thread.h>

/* Written at both ends of the stack. */
#define STACK_TOP_MARKER 0xfddb597d
#define STACK_BOTTOM_MARKER 0x7bf9dd5b
enum { STACK_MARKER_SIZE = sizeof(u32) };

extern void OS_ExitThread(void);
extern void OS_InitContext(OSThread *thread, void (*entry)(), void *stackTop);

/* The thread starts waiting. When woken it calls entry(arg) and returns to OS_ExitThread. */
void OS_CreateThread(OSThread *thread, void (*entry)(), void *arg, void *stackTop, int stackSize,
    int priority) {
    int irq = OS_DisableIrq();
    u32 *stackBottom;
    unsigned int id = OSi_GetUnusedThreadId();

    thread->priority = priority;
    thread->id = id;
    thread->state = OS_THREAD_WAITING;
    thread->unk74 = 0;
    OSi_InsertThreadToList(thread);
    thread->stackTop = stackTop;
    /* A descending stack can end at the linker label of the next object.
     * Subtract from the boundary address before forming pointers into the stack. */
    stackBottom = (u32 *)((unsigned int)stackTop - stackSize);
    thread->stackBottom = stackBottom;
    thread->unk98 = 0;
    *(u32 *)((unsigned int)thread->stackTop - STACK_MARKER_SIZE) = STACK_TOP_MARKER;
    *thread->stackBottom = STACK_BOTTOM_MARKER;
    /* here and below, the original stores the second pointer, then reloads it for the first */
    thread->joiners.tail = NULL;
    thread->joiners.head = thread->joiners.tail;
    OS_InitContext(thread, entry, (void *)((unsigned int)stackTop - STACK_MARKER_SIZE));
    thread->r[0] = (u32)arg;
    thread->r[14] = (u32)OS_ExitThread; /* where entry returns to */
    Fill32(0, stackBottom + 1, stackSize - 2 * sizeof(*stackBottom));
    thread->wantedMutex = NULL;
    thread->mutexes.head = NULL;
    thread->mutexes.tail = NULL;
    OS_SetThreadDestructor(thread, NULL);
    thread->queue = NULL;
    thread->next = NULL;
    thread->prev = thread->next;
    Fill32(0, &thread->socket, sizeof(thread->socket) + sizeof(thread->unkA8));
    thread->sleepAlarm = NULL;
    OS_RestoreIrq(irq);
}
