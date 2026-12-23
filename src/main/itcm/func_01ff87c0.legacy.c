/* Send `size` bytes of geometry commands to the FIFO by DMA, at most 0x1d8 bytes at a time, and
 * wait for the last piece to finish. */
typedef unsigned int u32;
typedef volatile unsigned int vu32;

extern void func_02093c20(u32 dmaNo, u32 src, u32 size, u32 dir);
extern void func_01ff8770(int ch, int sad, int dad, int ctrl);

void func_01ff87c0(u32 dmaNo, void *src, u32 size) {
    vu32 *control;
    u32 from = (u32)src;

    if (size == 0)
        return;
    func_02093c20(dmaNo, from, size, 0);
    control = &((vu32 *)0x040000b0)[dmaNo * 3 + 2];
    while (*control & 0x80000000) {}
    while (size != 0) {
        u32 piece = size > 0x1d8 ? 0x1d8 : size;
        func_01ff8770(dmaNo, from, 0x04000400, 0x84400000 | (piece >> 2));
        size -= piece;
        from += piece;
    }
    while (*control & 0x80000000) {}
}
