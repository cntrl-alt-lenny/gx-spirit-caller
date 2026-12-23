/* func_0208e300: write 0x1a to MMIO 0x4000400, tail-call
 * MI_Copy36B.
 */

extern int MI_Copy36B(int x);

int func_0208e300(int x) {
    *(volatile int *)0x4000400 = 0x1a;
    return MI_Copy36B(x);
}
