#include "../game/sound_commands.h"
#include "../game/system_start.h"
#include <nitro/os_irq.h>

int IsCommandAvailable(void) {
    int saved;
    int val;
    if (OS_IsRunOnEmulator() == 0) {
        return 1;
    }
    saved = OS_DisableIrq();
    *(volatile int *)0x04fff200 = 0x10;
    val = *(volatile int *)0x04fff200;
    OS_RestoreIrq(saved);
    return val != 0;
}
