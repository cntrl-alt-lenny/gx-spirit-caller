/* Cps_CopyMd5BlockBytes: copy `size` bytes from `src` to `dst` (func_02094688 takes the source first). */

extern void func_02094688(const void *src, void *dst, unsigned int size);

void Cps_CopyMd5BlockBytes(void *dst, const void *src, int size) {
    func_02094688(src, dst, size);
}
