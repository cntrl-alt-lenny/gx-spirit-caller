/* func_01ff86fc: program one DMA channel with interrupts off, wait two reads
 * of the DMA registers, and leave channel 0 in its reset state. */

typedef unsigned int u32;
typedef volatile unsigned int vu32;

extern int OS_DisableIrq(void);
extern void OS_RestoreIrq(int mask);

void func_01ff86fc(u32 dmaNo, u32 src, u32 dest, u32 ctrl) {
    int saved = OS_DisableIrq();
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
    OS_RestoreIrq(saved);
}
