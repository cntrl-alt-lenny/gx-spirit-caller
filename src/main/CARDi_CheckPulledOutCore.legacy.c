#include "game/card_service.h"
#include "game/pxi_callbacks.h"
#include <nitro/os_irq.h>

/* Selects the expected identity: the word at 0x027ff800 when this is zero, else at 0x027ffc00. */
#define CARD_ID_SELECTOR (*(unsigned short *)0x027ffc10)

#define PULLED_OUT_MESSAGE 0x11

/* `value` is the identity that the card shows now. When it is not the expected one, this acts as if
 * the other processor had said that the card is gone.
 * Exception allowed by the owner: `expected` is volatile, because the original writes it to the
 * stack and reads it back. */
void CARDi_CheckPulledOutCore(unsigned int value) {
    volatile unsigned int expected =
        *(unsigned int *)(CARD_ID_SELECTOR == 0 ? 0x027ff800 : 0x027ffc00);

    if (value != expected) {
        int enabled = OS_DisableIrq();

        CARDi_PulledOutCallback(PXI_TAG_CARD_PULLED_OUT, PULLED_OUT_MESSAGE, 0);
        OS_RestoreIrq(enabled);
    }
}
