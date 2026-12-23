/* func_ov002_0229cd5c: clear size bytes at dst. */

extern void *MI_CpuFill8(void *dst, int value, int size);

void *func_ov002_0229cd5c(void *dst, int size) {
    return MI_CpuFill8(dst, 0, size);
}
