#include "../../game/irq_callback.h"

/* Interrupt bit positions in callback order. */
unsigned short gOsiDmaTimerIrqBits[8] = {
    8, 9, 10, 11, /* DMA */
    3, 4, 5, 6,   /* timers */
};
