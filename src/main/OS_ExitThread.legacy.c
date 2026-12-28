#include "nitro/os_thread.h"

#include <nitro/os_irq.h>

extern OSThreadInfo gOsThreadInfo;
extern void OSi_ExitThread_ArgSpecified(OSThread *thread, int value);

void OS_ExitThread(void) {
    OS_DisableIrq();
    OSi_ExitThread_ArgSpecified(gOsThreadInfo.current, 0);
}
