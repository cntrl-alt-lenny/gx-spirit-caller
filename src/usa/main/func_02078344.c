/* func_02078344: arg-swap tail-call veneer to func_02094688 (memcpy).
 * Swaps r0<->r1 then tail-calls: caller passes (src,dst,n), forwards
 * (dst,src,n). Emitted as `ldr ip,=target; ...; bx ip` tail call.
 */

extern void *func_02094688(void *dst, const void *src, int n);

void *func_02078344(const void *src, void *dst, int n) {
    return func_02094688(dst, src, n);
}
