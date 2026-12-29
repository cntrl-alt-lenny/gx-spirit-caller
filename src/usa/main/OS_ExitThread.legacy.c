#include "../game/cps.h"
#include "../game/thread_ops.h"
#include <nitro/os_sync.h>
#include "nitro/os_thread.h"

#include <nitro/os_irq.h>

void OS_ExitThread(void) {
    OS_DisableIrq();
    OSi_ExitThread_ArgSpecified(gOsThreadInfo.current, 0);
}
