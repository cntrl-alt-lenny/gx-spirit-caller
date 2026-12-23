/* MIi_DmaSetParams_noInt: ITCM DMA channel programmer — set SAD/DAD/CNT, no IRQ mask.
 * Sibling of MIi_DmaSetParams (same address-view-split idiom, brief 201/221
 * C-23); this one skips the OS_DisableIrq/OS_RestoreIrq wrap. */

void MIi_DmaSetParams_noInt(int ch, int sad, int dad, int ctrl) {
    *(volatile int *)(0x04000000 + ch * 12 + 0xb0) = sad;
    {
        volatile int *dma_base = (volatile int *)0x040000b0;
        *(volatile int *)((char *)dma_base + ch * 12 + 4) = dad;
        *(volatile int *)((char *)dma_base + ch * 12 + 8) = ctrl;
    }
}
