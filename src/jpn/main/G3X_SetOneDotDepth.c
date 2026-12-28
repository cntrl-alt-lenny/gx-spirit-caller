/* G3X_SetOneDotDepth: store `(arg >> 9) & 0x7fff` to halfword at 0x04000610.
 *
 * Two pool-words (mask + addr); the asr-shift is folded into the AND
 * via ARM's barrel shifter.
 */

void G3X_SetOneDotDepth(int arg) {
    *(volatile unsigned short *)0x04000610 = (arg >> 9) & 0x7fff;
}
