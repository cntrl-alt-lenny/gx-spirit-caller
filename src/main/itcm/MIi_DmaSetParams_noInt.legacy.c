#define REG_BASE 0x04000000
#define REG_DMA0SAD 0x040000b0 /* source, destination and control; 12 bytes for each channel */

/* Sets the three registers of a DMA channel; the caller looks after the interrupts. */
void MIi_DmaSetParams_noInt(int channel, int source, int destination, int control) {
    /* Two ways of addressing, as in MIi_DmaSetParams: one way for all three, the bytes differ. */
    *(volatile int *)(REG_BASE + channel * 12 + 0xb0) = source;
    {
        volatile int *first = (volatile int *)REG_DMA0SAD;

        *(volatile int *)((char *)first + channel * 12 + 4) = destination;
        *(volatile int *)((char *)first + channel * 12 + 8) = control;
    }
}
