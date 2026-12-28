/* nitro/os.h: types of the operating system part of the SDK that our code uses.
 *
 * Worked out from this game's own code. The names of the types follow the SDK's naming; nothing here
 * is copied. Threads and mutexes are in nitro/os_thread.h. */
#ifndef NITRO_OS_H_
#define NITRO_OS_H_

#include <nitro/types.h>

/* A count of ticks, 64 bits. Evidence: the timer interrupt OSi_CountUpTick adds 1 to both words of
 * gOsTickOverflows with carry, OS_InitTick clears both, and OS_GetTick joins its low 48 bits with
 * the 16-bit hardware timer 0 below them. */
typedef u64 OSTick;

#endif
