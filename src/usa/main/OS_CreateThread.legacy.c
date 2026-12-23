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
extern void OS_SetThreadDestructor(void *, int);
extern void OS_ExitThread(void);
extern void OSi_InsertThreadToList(T *);
extern int OSi_GetUnusedThreadId(void);
extern void OS_InitContext(T *, int, int);

void OS_CreateThread(T *t, int a, int b, int *top, int size, int x) {
    int irq = OS_DisableIrq();
    int *bot;
    int id = OSi_GetUnusedThreadId();
    t->f70 = x;
    t->f6c = id;
    t->f64 = 0;
    t->f74 = 0;
    OSi_InsertThreadToList(t);
    t->f94 = top;
    bot = (int *)((char *)top - size);
    t->f90 = bot;
    t->f98 = 0;
    t->f94[-1] = 0xfddb597d;
    *t->f90 = 0x7bf9dd5b;
    t->fa0 = 0;
    t->f9c = t->fa0;
    OS_InitContext(t, a, (int)top - 4);
    t->f4 = b;
    t->f3c = (int)OS_ExitThread;
    Fill32(0, (char *)bot + 4, size - 8);
    t->f84 = 0;
    t->f88 = 0;
    t->f8c = 0;
    OS_SetThreadDestructor(t, 0);
    t->f78 = 0;
    t->f80 = 0;
    t->f7c = t->f80;
    Fill32(0, t->fa4, 12);
    t->fb0 = 0;
    OS_RestoreIrq(irq);
}
