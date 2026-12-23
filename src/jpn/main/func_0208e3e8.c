/* func_0208e3e8: store `(arg >> 9) & 0x7fff` to halfword at 0x04000610.
 *
 * Two pool-words (mask + addr); the asr-shift is folded into the AND
 * via ARM's barrel shifter.
 */

void func_0208e3e8(int arg) {
    *(volatile unsigned short *)0x04000610 = (arg >> 9) & 0x7fff;
}
