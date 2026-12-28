#include <nitro/os_thread.h>

extern int gOsExitThreadStack;
extern void OS_InitContext(unsigned int *, unsigned int, unsigned int);
extern void OSi_ExitThread(int value);
extern void OS_LoadContext(OSThread *);

void OSi_ExitThread_ArgSpecified(OSThread *thread, int value) {
    if (gOsExitThreadStack) {
        OS_InitContext((unsigned int *)thread, (unsigned int)OSi_ExitThread, gOsExitThreadStack);
        thread->r[0] = value;
        thread->cpsr |= 0x80;
        thread->state = 1;
        OS_LoadContext(thread);
    } else {
        OSi_ExitThread(value);
    }
}
