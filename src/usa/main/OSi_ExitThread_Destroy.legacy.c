#include <nitro/os_sync.h>
#include <nitro/os_thread.h>

extern OSThread **gOsCurrentThreadPtr;
extern void OSi_UnlockAllMutex(OSThread *thread);
extern OSThread *OSi_RemoveSpecifiedLinkFromQueue(OSThreadQueue *list, OSThread *target);
extern void OSi_RemoveThreadFromList(OSThread *thread);
extern void OS_RescheduleThread(void);
extern void OS_HaltForever(void);

/* Ends the thread that runs and asks for a switch to another; if none happens, it halts. Does not
 * return. */
void OSi_ExitThread_Destroy(void) {
    OSThread **current = gOsCurrentThreadPtr;
    OSThread *thread = *current;
    OSThreadQueue *queue;

    OS_DisableScheduler();
    OSi_UnlockAllMutex(thread);
    queue = thread->queue;
    if (queue != NULL) {
        OSi_RemoveSpecifiedLinkFromQueue(queue, thread);
    }
    OSi_RemoveThreadFromList(thread);
    thread->state = OS_THREAD_ENDED;
    OS_WakeupThread(&thread->joiners);
    OS_EnableScheduler();
    OS_RescheduleThread();
    OS_HaltForever();
}
