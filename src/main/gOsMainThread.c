#include <nitro/os_thread.h>

OSThread gOsMainThread;

/* OS_InitThread gives the idle thread a descending stack ending at gOsArenaInitialized. */
u32 gOsIdleStack[0xc8 / sizeof(u32)];
