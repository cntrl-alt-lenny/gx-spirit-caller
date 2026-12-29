/* PXI_Init: only calls PXI_InitFifo. */

#include "../game/pxi_callbacks.h"

void PXI_Init(void) {
    PXI_InitFifo();
}
