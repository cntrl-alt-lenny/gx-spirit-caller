#include <nitro/os_irq.h>
#include "../game/download_play.h"

void Mb_SetChildEventCallback(MbChildEventCallback callback) {
    int irq = OS_DisableIrq();

    gMbWork->childEventCallback = callback;
    OS_RestoreIrq(irq);
}
