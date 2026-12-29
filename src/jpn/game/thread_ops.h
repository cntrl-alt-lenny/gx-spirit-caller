#ifndef GAME_THREAD_OPS_H_
#define GAME_THREAD_OPS_H_

#include "../game/thread_sleep.h"
#include <nitro/os_message.h>

/* Manage threads and their queues, contexts and sleep state. */

extern void OS_DestroyThread(OSThread *thread);
extern int OS_JamMessage(OSMessageQueue *c, void *value, int flagarg);
extern int OS_ReadMessage(OSMessageQueue *c, void **out, int flagarg);
extern void OS_RescheduleThread(void);
extern void OS_SetThreadDestructor(OSThread *thread, void (*destructor)(int value));
extern void OSi_ExitThread(int value);
extern void OSi_ExitThread_ArgSpecified(OSThread *thread, int value);
extern void OSi_ExitThread_Destroy(void);
extern unsigned int OSi_GetUnusedThreadId(void);
extern void OSi_InsertThreadToList(OSThread *thread);
extern OSThread *OSi_RemoveSpecifiedLinkFromQueue(OSThreadQueue *list, OSThread *target);
extern void OSi_RemoveThreadFromList(OSThread *thread);
extern void OSi_UnlockAllMutex(OSThread *thread);

#endif /* GAME_THREAD_OPS_H_ */
