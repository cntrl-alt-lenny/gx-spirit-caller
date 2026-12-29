#include <nitro/os_irq.h>

#include "../game/wireless_library.h"

unsigned short WM_GetConnectedAIDs(void) {
    int saved = OS_DisableIrq();
    int aids = gWmSystemWork ? gWmSystemWork->connectedAids : 0;
    OS_RestoreIrq(saved);
    return (unsigned short)aids;
}
