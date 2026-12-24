/* OS_ExitThread: disable IRQs, then OSi_ExitThread_ArgSpecified(global->f4, 0). Legacy 1.2/sp2p3. */
#include <nitro/os_irq.h>

extern char gOsThreadInfo[];
extern void OSi_ExitThread_ArgSpecified(int, int);
void OS_ExitThread(void){
    OS_DisableIrq();
    OSi_ExitThread_ArgSpecified(*(int *)(gOsThreadInfo + 4), 0);
}
