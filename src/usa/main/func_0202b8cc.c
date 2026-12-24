/* func_0202b8cc: clone of 0202b89c with shift 0x1 instead of 0xa
 * (extracts bits 22..30 instead of 13..21).
 */

extern unsigned int *func_0202b2c8(int);

int func_0202b8cc(int arg0) {
    unsigned int v = *func_0202b2c8(arg0);
    unsigned int field = (v << 0x1) >> 0x17;
    if (field == 0x1ff) return 0;
    return (int)field * 10;
}
