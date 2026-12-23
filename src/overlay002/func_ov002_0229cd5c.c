/* func_ov002_0229cd5c: clear size bytes at dst through the fill helper
 * func_020945f4. */

extern void func_020945f4(void *dst, int value, int size);

void func_ov002_0229cd5c(void *dst, int size) {
    func_020945f4(dst, 0, size);
}
