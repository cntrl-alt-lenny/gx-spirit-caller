#include "game/card_service.h"
#include <nitro/os_irq.h>

/* Zero: the identity from the start of the program is at 0x027ff800, else at 0x027ffc00. */
#define IDENTITY_IS_COPIED (*(unsigned short *)0x027ffc10)

#define PULLED_OUT_FIFO_TAG 14
#define PULLED_OUT_MESSAGE 0x11

/* `value` is the identity that the card shows now. When it is not the one from the start of the
 * program, this acts as if the other processor had said that the card is gone.
 * Exception allowed by the owner: `expected` is volatile, because the original writes it to the
 * stack and reads it back. */
void CARDi_CheckPulledOutCore(unsigned int value) {
    volatile unsigned int expected =
        *(unsigned int *)(IDENTITY_IS_COPIED == 0 ? 0x027ff800 : 0x027ffc00);

    if (value != expected) {
        int enabled = OS_DisableIrq();

        CARDi_PulledOutCallback(PULLED_OUT_FIFO_TAG, PULLED_OUT_MESSAGE, 0);
        OS_RestoreIrq(enabled);
    }
}
