#include "game/pxi_callbacks.h"
#include "game/system_start.h"
#include <nitro/pxi.h>

/* Sends a command about the restart to the other processor; tries until it goes out. */
void OSi_SendToPxi(int command) {
    int word = command << 8;
    int flag = 0;

    do {
    } while (PXI_SendWordByFifo(PXI_TAG_RESET, word, flag) != 0);
}
