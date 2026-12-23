/* nitro/os_thread.h: threads, their queues and mutexes, as far as our code uses them.
 *
 * Worked out from this game's own code: offsets from the matched functions named below, sizes from
 * the distance between neighbouring objects in config/eur/arm9/symbols.txt. */
#ifndef NITRO_OS_THREAD_H_
#define NITRO_OS_THREAD_H_

#include <nitro/types.h>

typedef struct OSThread OSThread;
typedef struct OSMutex OSMutex;

/* Threads that wait for something, 8 bytes. Evidence: OSi_RemoveSpecifiedLinkFromQueue unlinks from
 * both ends. */
typedef struct OSThreadQueue {
    OSThread *head;
    OSThread *tail;
} OSThreadQueue;

/* The mutexes that a thread holds, 8 bytes. Evidence: OSi_EnqueueTail adds at the tail. */
typedef struct OSMutexQueue {
    OSMutex *head;
    OSMutex *tail;
} OSMutexQueue;

/* 0x18 bytes: data_0219b36c ends where data_0219b384 starts. Evidence: OS_LockMutex locks and
 * OS_UnlockMutex unlocks. */
struct OSMutex {
    OSThreadQueue waiting; /* 0x00 */
    OSThread *thread;      /* 0x08: the owner, NULL when free */
    s32 count;             /* 0x0c: how often the owner has locked it */
    OSMutex *next;         /* 0x10: in the owner's list */
    OSMutex *prev;         /* 0x14 */
};

/* 0xc0 bytes: data_0219b490 ends where data_0219b550 starts. Evidence: OS_CreateThread fills one. */
struct OSThread {
    u8 unk00[0x64];       /* saved registers, set up by OS_InitContext */
    u32 state;            /* 0x64: 0 waits, 1 can run, 2 has ended (OS_DestroyThread) */
    OSThread *nextInList; /* 0x68: OS_SelectThread walks it */
    u32 id;               /* 0x6c: counts up, OSi_GetUnusedThreadId */
    u32 priority;         /* 0x70: queues are sorted by it, the lowest number first */
    u32 unk74;
    OSThreadQueue *queue; /* 0x78: the queue it waits in */
    OSThread *prev;       /* 0x7c: in that queue */
    OSThread *next;       /* 0x80 */
    OSMutex *wantedMutex; /* 0x84: set by OS_LockMutex while it waits */
    OSMutexQueue mutexes; /* 0x88: the mutexes it holds */
    u32 *stackBottom;     /* 0x90: OS_CreateThread writes a marker at both ends */
    u32 *stackTop;        /* 0x94 */
    u32 unk98;
    OSThreadQueue joiners; /* 0x9c: woken by OS_DestroyThread when it ends */
    u32 unkA4[3];
    void *sleepAlarm; /* 0xb0: the alarm on the stack of func_02091768 */
    u8 unkB4[0xc];
};

/* The scheduler's state, data_021a63d0. Evidence: OSi_RescheduleThread. */
typedef struct OSThreadInfo {
    u16 switchPending;
    u16 switchBlocked;
    OSThread *current; /* 0x04 */
    OSThread *list;    /* 0x08: the first that can run is next, OS_SelectThread */
    void (*onSwitch)(OSThread *from, OSThread *to);
} OSThreadInfo;

#endif
