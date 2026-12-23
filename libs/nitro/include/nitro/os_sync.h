/* nitro/os_sync.h: threads, mutexes and messages.
 *
 * From our own matched code. Plain C types, because our files define u32 in two ways. `void *` is an
 * object whose type our files do not share yet. */
#ifndef NITRO_OS_SYNC_H_
#define NITRO_OS_SYNC_H_

#ifdef __cplusplus
extern "C" {
#endif

/* `entry` gets `arg`; the parameter list is open because many of our entry functions take none. */
void OS_CreateThread(void *thread, void (*entry)(), void *arg, void *stackTop, int stackSize, int priority);
void OS_JoinThread(void *thread);
void OS_YieldThread(void);
/* The thread that runs waits in the queue; NULL is allowed and means no queue. */
void OS_SleepThread(void *queue);
void OS_WakeupThread(void *queue);
void OS_WakeupThreadDirect(void *thread);
void OS_InitMutex(void *mutex);
void OS_LockMutex(void *mutex);
void OS_UnlockMutex(void *mutex);
/* Bit 0 of flags: wait while the queue is full. Returns 1 when the message was stored. */
int OS_SendMessage(void *queue, void *message, int flags);
int OS_ReceiveMessage(void *queue, void *message, int flags);
/* `buffer` has room for `capacity` pointers. */
void OS_InitMessageQueue(void *queue, void *buffer, int capacity);
int OS_TryLockMutex(void *mutex);
void OS_ExitThread(void);
int OS_IsThreadTerminated(void *thread);
int OS_GetThreadPriority(void *thread);
/* Returns 0 when the thread is not in the list. */
int OS_SetThreadPriority(void *thread, int priority);
void OSi_RescheduleThread(void);
/* Both return the count from before the call. Threads change only while it is 0. */
unsigned int OS_DisableScheduler(void);
unsigned int OS_EnableScheduler(void);

#ifdef __cplusplus
}
#endif

#endif
