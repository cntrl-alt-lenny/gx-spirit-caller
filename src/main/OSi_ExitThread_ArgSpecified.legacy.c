typedef struct {
    unsigned int state;
    int value;
    char pad[0x64 - 8];
    int flag;
} Thread;

extern int gOsExitThreadStack;
extern void OS_InitContext(unsigned int *, unsigned int, unsigned int);
extern void OSi_ExitThread(int value);
extern void OS_LoadContext(Thread *);

void OSi_ExitThread_ArgSpecified(Thread *thread, int value) {
    if (gOsExitThreadStack) {
        OS_InitContext((unsigned int *)thread, (unsigned int)OSi_ExitThread, gOsExitThreadStack);
        thread->value = value;
        thread->state |= 0x80;
        thread->flag = 1;
        OS_LoadContext(thread);
    } else {
        OSi_ExitThread(value);
    }
}
