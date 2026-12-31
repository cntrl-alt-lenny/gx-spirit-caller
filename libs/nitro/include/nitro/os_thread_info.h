/* nitro/os_thread_info.h: the scheduler's state. Plain C types, because our files define u32 in two
 * ways and both kinds of file use it. */
#ifndef NITRO_OS_THREAD_INFO_H_
#define NITRO_OS_THREAD_INFO_H_

#include <nitro/os_thread_queue.h>

/* The type of gOsThreadInfo. Evidence: OSi_RescheduleThread. */
typedef struct OSThreadInfo {
    unsigned short switchPending;
    unsigned short switchBlocked;
    OSThread *current; /* 0x04 */
    OSThread *list;    /* 0x08: the first that can run is next, OS_SelectThread */
    void (*onSwitch)(OSThread *from, OSThread *to);
} OSThreadInfo;

extern OSThreadInfo gOsThreadInfo;

#endif
