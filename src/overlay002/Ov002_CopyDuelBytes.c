extern void MI_CpuCopyBytes(const void *src, void *dst, int size);

void Ov002_CopyDuelBytes(void *destination, const void *source, int size) {
    MI_CpuCopyBytes(source, destination, size);
}
