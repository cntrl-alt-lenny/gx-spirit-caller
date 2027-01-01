#include "game/pxi_callbacks.h"
#include <nitro/pxi.h>

/* Sends one word about power to the other processor; tries until it goes out. */
void PMi_SendPxiData(int data) {
    int flag = 0;

    do {
    } while (PXI_SendWordByFifo(PXI_TAG_POWER, data, flag) != 0);
}
