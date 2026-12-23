/* OS_ExitThread: disable IRQs, then OSi_ExitThread_ArgSpecified(global->f4, 0). Legacy 1.2/sp2p3. */
#include <nitro/os_irq.h>

extern char data_021a62f0[];
extern void OSi_ExitThread_ArgSpecified(int, int);
void OS_ExitThread(void){
    OS_DisableIrq();
    OSi_ExitThread_ArgSpecified(*(int *)(data_021a62f0 + 4), 0);
}
