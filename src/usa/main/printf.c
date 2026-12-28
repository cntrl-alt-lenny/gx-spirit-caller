/* printf to standard output. It means to hold that stream's lock, but as in __exit the 0 of
 * OS_TryLockMutex is taken for success, so it can write while another thread has the mutex. */
#include <nitro/os_sync.h>
#include <nitro/os_thread.h>

#include "../game/standard_file.h"

/* This lock's entry in gRuntimeLockOwners and gCriticalRegionNestCounts. */
#define STDOUT_LOCK 3

extern int __FileWrite(void *stream, const char *text, int size);
extern int __pformatter(int (*write)(void *, const char *, int), void *context, char *fmt,
                        char *ap);
extern StandardFile gStdioOutputStreams[]; /* standard output */
extern OSThreadInfo gOsThreadInfo;
extern int gRuntimeLockOwners[];        /* per lock, the id of the thread recorded as its owner */
extern int gCriticalRegionNestCounts[]; /* per lock, how deep that thread's calls are */

int printf(const char *fmt, ...) {
    char *ap;
    int result;

    /* -1 asks for a byte stream; a wide or closed one refuses. */
    if (Runtime_SetStreamOrientation(gStdioOutputStreams, -1) >= 0) {
        return -1;
    }
    if (OS_TryLockMutex(&gRuntimeStdoutMutex.mutex) == 0) {
        gRuntimeLockOwners[STDOUT_LOCK] = gOsThreadInfo.current->id;
        gCriticalRegionNestCounts[STDOUT_LOCK] = 1;
    } else if (gRuntimeLockOwners[STDOUT_LOCK] == gOsThreadInfo.current->id) {
        gCriticalRegionNestCounts[STDOUT_LOCK] = gCriticalRegionNestCounts[STDOUT_LOCK] + 1;
    } else {
        OS_LockMutex(&gRuntimeStdoutMutex.mutex);
        gRuntimeLockOwners[STDOUT_LOCK] = gOsThreadInfo.current->id;
        gCriticalRegionNestCounts[STDOUT_LOCK] = 1;
    }
    /* The arguments after fmt. */
    ap = (char *)(((unsigned int)&fmt & ~3u) + 4);
    result = __pformatter(__FileWrite, gStdioOutputStreams, (char *)fmt, ap);
    if (--gCriticalRegionNestCounts[STDOUT_LOCK] == 0) {
        OS_UnlockMutex(&gRuntimeStdoutMutex.mutex);
    }
    return result;
}
