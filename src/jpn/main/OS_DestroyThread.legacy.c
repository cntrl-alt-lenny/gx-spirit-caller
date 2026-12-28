#include <nitro/os_irq.h>
#include <nitro/os_sync.h>
#include <nitro/os_thread.h>

extern OSThreadInfo gOsThreadInfo;
extern void OS_RescheduleThread(void);
extern void OSi_ExitThread_Destroy(void);
extern void OSi_CancelThreadAlarmForSleep(OSThread *thread);
extern void OSi_RemoveThreadFromList(OSThread *thread);
extern OSThread *OSi_RemoveSpecifiedLinkFromQueue(OSThreadQueue *list, OSThread *target);
extern void OSi_UnlockAllMutex(OSThread *thread);

/* Ends a thread from outside: frees its mutexes and wakes the threads that wait for its end. The
 * thread that runs ends itself, and that call does not return. */
void OS_DestroyThread(OSThread *thread) {
    OSThreadQueue *queue;
    int irq = OS_DisableIrq();

    if (gOsThreadInfo.current == thread) {
        OSi_ExitThread_Destroy();
    }
    OS_DisableScheduler();
    OSi_UnlockAllMutex(thread);
    OSi_CancelThreadAlarmForSleep(thread);
    queue = thread->queue;
    if (queue != NULL) {
        OSi_RemoveSpecifiedLinkFromQueue(queue, thread);
    }
    OSi_RemoveThreadFromList(thread);
    thread->state = OS_THREAD_ENDED;
    OS_WakeupThread(&thread->joiners);
    OS_EnableScheduler();
    OS_RestoreIrq(irq);
    OS_RescheduleThread();
}
