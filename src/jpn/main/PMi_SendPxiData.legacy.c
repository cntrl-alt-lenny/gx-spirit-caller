#include <nitro/pxi.h>

void PMi_SendPxiData(int data) {
    int c = 0;

    do {
    } while (PXI_SendWordByFifo(0x8, data, c) != 0);
}
