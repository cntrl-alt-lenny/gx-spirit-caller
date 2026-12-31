#ifndef GAME_RUNTIME_LOCKS_H_
#define GAME_RUNTIME_LOCKS_H_

#include <nitro/os_thread.h>

typedef void (*SignalHandler)(int);

/* This code's own record, which can differ from the mutex: it takes the 0 of OS_TryLockMutex, which
 * says that another thread has the mutex, for success. */
enum { RUNTIME_LOCK_COUNT = 9 };        /* from the distance of the two tables; the highest used is 7 */
extern int gRuntimeLockOwners[RUNTIME_LOCK_COUNT];    /* the id of the thread recorded as owner */
extern int gCriticalRegionNestCounts[RUNTIME_LOCK_COUNT];    /* how deep that thread's calls are */
extern OSMutex gRuntimeSignalMutex;
extern SignalHandler gSignalHandlers[7];    /* of the signals 1 to 7 */

#endif /* GAME_RUNTIME_LOCKS_H_ */
