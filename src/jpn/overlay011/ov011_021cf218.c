/* Ov011_IsScriptOver: test byte at bits 21..28 of state[0x2b0] is zero.
 * Returns 1 if that 8-bit field is zero, else 0.
 *
 * (x << 3) >> 24 extracts bits 21..28 unsigned. `movs` sets flags so
 * the subsequent cmp-free equality test works. The classic "is-zero?
 * return bool" shape with an extracted field.
 */

extern char data_ov011_021d3f20[];

int Ov011_IsScriptOver(void) {
    int v = *(int *)(data_ov011_021d3f20 + 0x2b0);
    return (((unsigned int)(v << 3) >> 24) == 0);
}
