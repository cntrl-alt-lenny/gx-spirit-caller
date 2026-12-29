/* Cps_CopyMd5ResultBytes: copy `size` bytes from `src` to `dst` (MI_CpuCopyBytes takes the source first). */

extern void MI_CpuCopyBytes(const void *src, void *dst, unsigned int size);

void Cps_CopyMd5ResultBytes(void *dst, const void *src, int size) {
    MI_CpuCopyBytes(src, dst, size);
}
