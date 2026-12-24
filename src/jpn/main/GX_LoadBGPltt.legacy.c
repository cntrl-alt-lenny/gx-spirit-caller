extern int gGxDmaChannel;
extern void MI_DmaCopy16(int ch, void *src, int dst, unsigned int n);
extern void MIi_CpuCopy16(void *src, int dst, unsigned int n);

void GX_LoadBGPltt(void *src, int off, unsigned int n)
{
    if (gGxDmaChannel != -1 && n > 0x1c) {
        MI_DmaCopy16(gGxDmaChannel, src, off + 0x05000000, n);
        return;
    }
    MIi_CpuCopy16(src, off + 0x05000000, n);
}
