/* func_0207835c: arg-swap tail-call veneer to func_02094688 (memcpy).
 * Identical to func_02078344; swaps r0<->r1 and tail-calls.
 */

extern void *func_02094688(void *dst, const void *src, int n);

void *func_0207835c(const void *src, void *dst, int n) {
    return func_02094688(dst, src, n);
}
