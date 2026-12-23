/* func_02073ec4: returns `(arg ^ 0xffff) & 0xffff` if non-zero, else 0xffff.
 *
 * mwcc reuses the pool-loaded 0xffff as both the XOR mask and the
 * fallback return value (when the masked XOR is zero).
 */

unsigned int func_02073ec4(unsigned int arg) {
    unsigned int x = (arg ^ 0xffff) & 0xffff;
    return x ? x : 0xffff;
}
