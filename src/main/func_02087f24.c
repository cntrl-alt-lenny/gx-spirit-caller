/* func_02087f24: deref-then-tail-call. tail-call
 * func_02087954(*handle, frames); frames stays in r1.
 *
 *     ldr ip, .L_02087f30
 *     ldr r0, [r0, #0x0]
 *     bx  ip
 *  .L_02087f30: .word func_02087954
 */

extern void func_02087954(void *player, int frames);

void func_02087f24(void **handle, int frames) {
    func_02087954(*handle, frames);
}
