#include "../game/system_start.h"
#include <nitro/pxi.h>

void OSi_SendToPxi(int a) {
    int shifted = a << 8;
    int c = 0;

    do {
    } while (PXI_SendWordByFifo(0xc, shifted, c) != 0);
}
