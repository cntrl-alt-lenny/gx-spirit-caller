#include "game/pxi_callbacks.h"
#include <nitro/pxi.h>

/* Sends a 0 instead of a list of commands: the sound processor shall do those it has (guess). */
void RequestCommandProc(void) {
    while (PXI_SendWordByFifo(PXI_TAG_SOUND, 0, 0) < 0) {
    }
}
