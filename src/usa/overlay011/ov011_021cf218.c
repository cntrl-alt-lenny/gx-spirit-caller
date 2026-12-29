/* Ov011_IsMapScriptIdle: test byte at bits 21..28 of state[0x2b0] is zero.
 * Returns 1 if that 8-bit field is zero, else 0.
 *
 * (x << 3) >> 24 extracts bits 21..28 unsigned. `movs` sets flags so
 * the subsequent cmp-free equality test works. The classic "is-zero?
 * return bool" shape with an extracted field.
 */

extern char gOv011_MapScene[];

int Ov011_IsMapScriptIdle(void) {
    int v = *(int *)(gOv011_MapScene + 0x2b0);
    return (((unsigned int)(v << 3) >> 24) == 0);
}
