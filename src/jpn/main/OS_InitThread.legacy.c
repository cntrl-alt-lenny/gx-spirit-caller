#include "../game/os_state.h"
#include "../game/stack_layout.h"
#include "../game/thread_state.h"
#include <nitro/os_sync.h>
#include <nitro/os_thread.h>

#define MAIN_THREAD_PRIORITY 16
#define IDLE_THREAD_PRIORITY 31
#define IDLE_STACK_SIZE 200

/* OS_InitThread stores the address of the scheduler's state here. Who reads it is not known. */
#define THREAD_INFO_POINTER (*(OSThreadInfo **)0x027fffa0)

extern OSThread gOsMainThread;
extern OSThread *gOsThreadInfo_CurrentThread; /* gOsThreadInfo.current */
extern int OS_SetSwitchThreadCallback(int callback);
extern void OSi_IdleThreadProc(void);

/* Makes the code that runs now the main thread, and starts the thread that runs when no other can.
 * Exception allowed by the owner: the two stack sizes are constants of the linker, because the
 * original loads them as addresses and subtracts them at run time; it also tests the main one. */
void OS_InitThread(void) {
    u32 stackBottom;

    if (gOsThreadAvailable) {
        return;
    }

    gOsThreadAvailable = 1;

    gOsCurrentThreadPtr = &gOsThreadInfo_CurrentThread;
    gOsMainThread.priority = MAIN_THREAD_PRIORITY;
    gOsMainThread.id = 0;
    gOsMainThread.state = OS_THREAD_READY;
    gOsMainThread.nextInList = NULL;
    gOsMainThread.unk74 = 0;
    gOsThreadInfo.list = &gOsMainThread;
    gOsThreadInfo.current = &gOsMainThread;

    if (MAIN_STACK_SIZE <= 0) {
        stackBottom = DTCM_FREE_START - MAIN_STACK_SIZE;
    } else {
        stackBottom = MAIN_STACK_TOP - MAIN_STACK_SIZE;
    }

    gOsMainThread.stackTop = (u32 *)MAIN_STACK_TOP;
    gOsMainThread.stackBottom = (u32 *)stackBottom;
    gOsMainThread.unk98 = 0;
    gOsMainThread.stackTop[-1] = STACK_TOP_MARKER;
    gOsMainThread.stackBottom[0] = STACK_BOTTOM_MARKER;
    gOsMainThread.joiners.tail = NULL;
    gOsMainThread.joiners.head = NULL;

    gOsThreadInfo.switchPending = 0;
    gOsThreadInfo.switchBlocked = 0;
    THREAD_INFO_POINTER = &gOsThreadInfo;
    OS_SetSwitchThreadCallback(0);

    /* The stack is gOsIdleStack. It ends where the next object, gOsArenaInitialized, begins. */
    OS_CreateThread(&gOsIdleThread, OSi_IdleThreadProc, NULL, &gOsArenaInitialized,
                    IDLE_STACK_SIZE, IDLE_THREAD_PRIORITY);
    gOsIdleThread.priority = IDLE_THREAD_PRIORITY + 1; /* after every other thread */
    gOsIdleThread.state = OS_THREAD_READY;
}
