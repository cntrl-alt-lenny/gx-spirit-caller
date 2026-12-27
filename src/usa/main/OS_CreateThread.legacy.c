#include <nitro/mi.h>
#include <nitro/os_irq.h>

typedef struct T {
    char _p0[4];
    int f4;
    char _p8[0x3c - 8];
    int f3c;
    char _p40[0x64 - 0x40];
    int f64;
    char _p68[4];
    int f6c;
    int f70;
    int f74;
    int f78;
    int f7c;
    int f80;
    int f84;
    int f88;
    int f8c;
    int *f90;
    int *f94;
    int f98;
    int f9c;
    int fa0;
    int fa4[3];
    int fb0;
} T;

extern void OS_SetThreadDestructor(void *, int value);
extern void OS_ExitThread(void);
extern void OSi_InsertThreadToList(T *node);
extern int OSi_GetUnusedThreadId(void);
extern void OS_InitContext(T *, int, int);

void OS_CreateThread(T *thread, int entry, int arg, int *stackTop, int stackSize, int priority) {
    int irq = OS_DisableIrq();
    int *bot;
    int id = OSi_GetUnusedThreadId();
    thread->f70 = priority;
    thread->f6c = id;
    thread->f64 = 0;
    thread->f74 = 0;
    OSi_InsertThreadToList(thread);
    thread->f94 = stackTop;
    bot = (int *)((char *)stackTop - stackSize);
    thread->f90 = bot;
    thread->f98 = 0;
    thread->f94[-1] = 0xfddb597d;
    *thread->f90 = 0x7bf9dd5b;
    thread->fa0 = 0;
    thread->f9c = thread->fa0;
    OS_InitContext(thread, entry, (int)stackTop - 4);
    thread->f4 = arg;
    thread->f3c = (int)OS_ExitThread;
    Fill32(0, (char *)bot + 4, stackSize - 8);
    thread->f84 = 0;
    thread->f88 = 0;
    thread->f8c = 0;
    OS_SetThreadDestructor(thread, 0);
    thread->f78 = 0;
    thread->f80 = 0;
    thread->f7c = thread->f80;
    Fill32(0, thread->fa4, 12);
    thread->fb0 = 0;
    OS_RestoreIrq(irq);
}
