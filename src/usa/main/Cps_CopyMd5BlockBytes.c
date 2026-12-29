/* Cps_CopyMd5BlockBytes: copy `size` bytes from `src` to `dst` (MI_CpuCopyBytes takes the source first). */

extern void MI_CpuCopyBytes(const void *src, void *dst, unsigned int size);

void Cps_CopyMd5BlockBytes(void *dst, const void *src, int size) {
    MI_CpuCopyBytes(src, dst, size);
}
