extern int data_021023bc;
extern void MI_DmaCopy16(int ch, void *src, int dst, unsigned int n);
extern void MIi_CpuCopy16(void *src, int dst, unsigned int n);

void GX_LoadBGPltt(void *src, int off, unsigned int n)
{
    if (data_021023bc != -1 && n > 0x1c) {
        MI_DmaCopy16(data_021023bc, src, off + 0x05000000, n);
        return;
    }
    MIi_CpuCopy16(src, off + 0x05000000, n);
}
