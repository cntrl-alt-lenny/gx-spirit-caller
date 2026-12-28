#include <nitro/os_irq.h>
#include "../game/wifi_session.h"

/* This console's player number on the local wireless. */
unsigned short Link_ReadStoredPlayerId(LinkWireless *wireless) {
    int irq = OS_DisableIrq();
    unsigned short id = wireless->localPlayerId;

    OS_RestoreIrq(irq);
    return id;
}
