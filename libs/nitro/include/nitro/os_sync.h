/* nitro/os_sync.h: threads, mutexes and messages.
 *
 * From our own matched code. Plain C types, because our files define u32 in two ways. The structs
 * are in <nitro/os_thread.h>. Where an object is `void *` here, the definition takes `void *`
 * too. */
#ifndef NITRO_OS_SYNC_H_
#define NITRO_OS_SYNC_H_

#ifdef __cplusplus
extern "C" {
#endif

struct OSThread;
struct OSThreadQueue;
struct OSMutex;

/* `entry` gets `arg`; the parameter list is open because many of our entry functions take none. */
void OS_CreateThread(struct OSThread *thread, void (*entry)(), void *arg, void *stackTop,
    int stackSize, int priority);
void OS_JoinThread(struct OSThread *thread);
void OS_YieldThread(void);
/* The thread that runs waits in the queue; NULL is allowed and means no queue. */
void OS_SleepThread(void *queue);
void OS_WakeupThread(struct OSThreadQueue *queue);
void OS_WakeupThreadDirect(void *thread);
void OS_InitMutex(struct OSMutex *mutex);
void OS_LockMutex(struct OSMutex *mutex);
void OS_UnlockMutex(struct OSMutex *mutex);
/* Bit 0 of flags: wait while the queue is full. Returns 1 when the message was stored. */
int OS_SendMessage(void *queue, void *message, int flags);
int OS_ReceiveMessage(void *queue, void *message, int flags);
/* `buffer` has room for `capacity` pointers. */
void OS_InitMessageQueue(void *queue, void *buffer, int capacity);
int OS_TryLockMutex(struct OSMutex *mutex);
void OS_ExitThread(void);
int OS_IsThreadTerminated(struct OSThread *thread);
int OS_GetThreadPriority(struct OSThread *thread);
/* Returns 0 when the thread is not in the list or is the idle thread. */
int OS_SetThreadPriority(struct OSThread *thread, unsigned long priority);
void OSi_RescheduleThread(void);
/* Both return the count from before the call. Threads change only while it is 0. */
unsigned int OS_DisableScheduler(void);
unsigned int OS_EnableScheduler(void);

#ifdef __cplusplus
}
#endif

#endif
