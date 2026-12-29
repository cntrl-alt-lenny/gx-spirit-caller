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
extern MemoryState gMemoryState;

/* The state of the unpacking of a file in chunks, which can end anywhere in the packed data. */
typedef struct Unpacker {
    u8 *dst;                        /* where the next byte goes */
    int remaining;                  /* unpacked bytes to come */
    u16 unk08;
    u8 unk0a;
    u8 flags, flagsLeft;            /* 0x0b: one bit for each item, the top one first */
    u8 copyStart, hasCopyStart;     /* 0x0d: the first byte of a copy, when it has been read */
} Unpacker;                         /* 0x10 bytes */

extern void *Memory_AllocForGroup(int size, int alignment, int group);
extern void Memory_FreeBlock(void *block);
extern void Memory_FreeIfGroup(void *block, void *heap, int group);
extern void Memory_FreeGroups(void);

#endif /* GAME_MEMORY_H_ */
