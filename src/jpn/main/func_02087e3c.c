/* func_02087e3c: deref-then-tail-call. tail-call
 * func_0208786c(*handle, frames); frames stays in r1.
 */

extern void func_0208786c(void *player, int frames);

void func_02087e3c(void **handle, int frames) {
    func_0208786c(*handle, frames);
}
