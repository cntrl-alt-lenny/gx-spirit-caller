/* func_0202b89c: bitfield extract from helper-returned struct, multiply
 * by 10 unless field == 0x1ff (saturate to 0). Family of 4 clones with
 * different shift amounts and saturate values.
 */

extern unsigned int *func_0202b2c8(void);

int func_0202b89c(int unused0) {
    unsigned int v = *func_0202b2c8();
    unsigned int field = (v << 0xa) >> 0x17;
    if (field == 0x1ff) return 0;
    return (int)field * 10;
}
