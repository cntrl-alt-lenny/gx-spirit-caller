#ifndef GAME_RUNTIME_LOCKS_H_
#define GAME_RUNTIME_LOCKS_H_

#include <nitro/os_thread.h>

typedef void (*SignalHandler)(int);

/* This code's own record, which can differ from the mutex: it takes the 0 of OS_TryLockMutex, which
 * says that another thread has the mutex, for success. */
extern int gRuntimeLockOwners[];    /* per lock, the id of the thread recorded as its owner */
extern int gCriticalRegionNestCounts[];    /* per lock, how deep that thread's calls are */
extern OSMutex gRuntimeSignalMutex;
extern SignalHandler gSignalHandlers[];

#endif /* GAME_RUNTIME_LOCKS_H_ */
