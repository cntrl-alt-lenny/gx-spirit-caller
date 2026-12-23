/* Program one DMA channel, wait two reads of the DMA registers, and leave channel 0 in its
 * reset state (MIi_DmaSetParams_wait without the interrupt lock). */
typedef unsigned int u32;
typedef volatile unsigned int vu32;

void MIi_DmaSetParams_wait_noInt(u32 dmaNo, u32 src, u32 dest, u32 ctrl) {
    vu32 *p = (vu32 *)(dmaNo * 12 + 0x040000b0);

    *p = src;
    p[1] = dest;
    p[2] = ctrl;
    {
        u32 dummy = *(vu32 *)0x040000b0;
    }
    {
        u32 dummy = *(vu32 *)0x040000b0;
    }
    if (dmaNo == 0) {
        p[0] = 0;
        p[1] = 0;
        p[2] = 0x81400001;
    }
    {
        u32 dummy = *(vu32 *)0x040000b0;
    }
    {
        u32 dummy = *(vu32 *)0x040000b0;
    }
}
