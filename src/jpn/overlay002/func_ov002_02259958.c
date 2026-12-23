/* func_ov002_02259958: clone of func_ov002_02259804 with different
 * tail-call target (func_ov002_021e2fc4).
 */

extern int func_ov002_021e2fc4(unsigned int packed, int b, int c);

int func_ov002_02259958(int a, unsigned int b) {
    unsigned int packed = (((unsigned int)a << 31) & 0x80000000u) | 0x500000u | (b & 0xffffu);
    return func_ov002_021e2fc4(packed, 0, 0);
}
