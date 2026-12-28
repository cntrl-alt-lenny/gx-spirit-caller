/* The DMA channel for reading the game card (gFsDefaultDmaNo). */

extern void *gFsDefaultDmaNo;

void *Fs_GetRomDmaChannel(void) {
    return gFsDefaultDmaNo;
}
