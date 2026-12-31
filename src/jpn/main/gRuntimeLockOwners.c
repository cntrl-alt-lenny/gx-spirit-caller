#include "../game/runtime_locks.h"

/* Of variables with the same size, the compiler places the first one last. */
int gCriticalRegionNestCounts[RUNTIME_LOCK_COUNT];
int gRuntimeLockOwners[RUNTIME_LOCK_COUNT];
