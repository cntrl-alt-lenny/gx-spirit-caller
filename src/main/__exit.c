/* __exit: calls the registered functions, the last one first, and ends the program. */
#include <nitro/os_sync.h>
#include <nitro/os_thread.h>

typedef void (*ExitFunction)(void);

typedef struct {
    ExitFunction last;          /* 0x0: called after all the others */
    ExitFunction beforeExit;    /* 0x4: called by exit */
    int count;                  /* 0x8: functions in gExitFunctions */
    int isAborting;             /* 0xc: set by abort */
} ExitWork;

extern OSThreadInfo gOsThreadInfo;
extern ExitWork gExitState[]; /* one; the code differs if it is not declared as an array */
extern ExitFunction gExitFunctions[];
extern OSMutex gRuntimeExitMutex;   /* of the exit functions */
/* This code's own record, which can differ from the mutex: it takes the 0 of OS_TryLockMutex, which
 * says that another thread has the mutex, for success. */
extern int gRuntimeLockOwners;          /* the id of the thread recorded here last */
extern int gCriticalRegionNestCounts;   /* how deep the calls of that thread are nested */
struct StandardFile;
extern int Runtime_FlushStream(struct StandardFile *stream);
extern void Runtime_ExitProcess(void *status);

void __exit(int status) {
    if (OS_TryLockMutex(&gRuntimeExitMutex) == 0) {
        gRuntimeLockOwners = gOsThreadInfo.current->id;
        gCriticalRegionNestCounts = 1;
    } else if (gRuntimeLockOwners == gOsThreadInfo.current->id) {
        gCriticalRegionNestCounts++;
    } else {
        OS_LockMutex(&gRuntimeExitMutex);
        gRuntimeLockOwners = gOsThreadInfo.current->id;
        gCriticalRegionNestCounts = 1;
    }
    while (gExitState[0].count > 0) {
        gExitFunctions[--gExitState[0].count]();
    }
    if (--gCriticalRegionNestCounts == 0) {
        OS_UnlockMutex(&gRuntimeExitMutex);
    }
    if (gExitState[0].last != 0) {
        gExitState[0].last();
        gExitState[0].last = 0;
    }
    Runtime_ExitProcess((void *)Runtime_FlushStream(0));
}
