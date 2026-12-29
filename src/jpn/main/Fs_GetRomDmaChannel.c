/* The DMA channel for reading the game card (gFsDefaultDmaNo). */

#include "../game/file_system.h"

int Fs_GetRomDmaChannel(void) {
    return gFsDefaultDmaNo;
}
