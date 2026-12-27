#include <nitro/os_irq.h>

void MI_WaitDma(int ch) {
    int mask = OS_DisableIrq();
    {
        volatile int *dma_base = (volatile int *)0x040000b0;
        volatile int *dma_ctrl = &dma_base[ch * 3 + 2];
        while (*dma_ctrl & 0x80000000) {
            /* spin */
        }
    }
    if (ch == 0) {
        *(volatile int *)(0x04000000 + ch * 12 + 0xb0) = 0;
        {
            volatile int *dma_base = (volatile int *)0x040000b0;
            *(volatile int *)((char *)dma_base + ch * 12 + 4) = 0;
            *(volatile int *)((char *)dma_base + ch * 12 + 8) = 0x81400001;
        }
    }
    OS_RestoreIrq(mask);
}
