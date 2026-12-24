/* OS_DestroyThread: thread/task teardown under an IRQ-disabled critical
 * section. If param0 is the "current" thread (gOsThreadInfo's +0x4
 * field), fire OSi_ExitThread_Destroy() first. Then unconditionally run a
 * fixed teardown sequence, conditionally notifying OSi_RemoveSpecifiedLinkFromQueue if
 * param0->+0x78 is set, and finish outside the critical section with
 * OS_RescheduleThread(). */

#include <nitro/os_irq.h>
#include <nitro/os_sync.h>

extern int gOsThreadInfo;

extern void OS_RescheduleThread(void);
extern void OSi_ExitThread_Destroy(void);
extern void OSi_CancelThreadAlarmForSleep(void *thread);
extern void OSi_RemoveThreadFromList(void *thread);
extern void *OSi_RemoveSpecifiedLinkFromQueue(int a, void *thread);
extern void OSi_UnlockAllMutex(void *thread);

void OS_DestroyThread(void *param0)
{
    void *field78;
    int irq_state = OS_DisableIrq();

    if (*(void **)((char *)&gOsThreadInfo + 0x4) == param0)
        OSi_ExitThread_Destroy();

    OS_DisableScheduler();
    OSi_UnlockAllMutex(param0);
    OSi_CancelThreadAlarmForSleep(param0);

    field78 = *(void **)((char *)param0 + 0x78);
    if (field78 != 0)
        OSi_RemoveSpecifiedLinkFromQueue((int)field78, param0);

    OSi_RemoveThreadFromList(param0);
    *(int *)((char *)param0 + 0x64) = 2;
    OS_WakeupThread((char *)param0 + 0x9c);
    OS_EnableScheduler();

    OS_RestoreIrq(irq_state);
    OS_RescheduleThread();
}
