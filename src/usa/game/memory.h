#ifndef GAME_MEMORY_H_
#define GAME_MEMORY_H_

#include "game/types.h"

/* Overlay_Request records two indices. Overlay_LoadRequested keeps the IDs actually
 * loaded so the next request can unload them. Group numbers belong to allocations. */
typedef struct {
    int requested, requestedSecond;
    int loadedId, secondId;
    u32 loaded : 1, pending : 1, : 30;
    int (*start)(void);
    int blocks;
    void *heap;
} MemoryState;                      /* 0x20 bytes */
extern MemoryState data_02104e3c;

extern void *Task_PostLocked(int size, int alignment, int group);
extern void Task_InvokeLocked(void *block);
extern void Memory_FreeIfGroup(void *block, void *heap, int group);
extern void Memory_FreeGroups(void);

#endif /* GAME_MEMORY_H_ */
