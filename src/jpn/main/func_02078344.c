/* func_02078344: copy `size` bytes from `src` to `dst` (func_02094688 takes the source first). */

extern void func_02094688(const void *src, void *dst, unsigned int size);

void func_02078344(void *dst, const void *src, int size) {
    func_02094688(src, dst, size);
}
