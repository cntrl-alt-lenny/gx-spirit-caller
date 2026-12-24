/* Card_GetAttack: bitfield extract from helper-returned struct, multiply
 * by 10 unless field == 0x1ff (saturate to 0). Family of 4 clones with
 * different shift amounts and saturate values.
 */

extern unsigned int *Card_GetData(int);

int Card_GetAttack(int arg0) {
    unsigned int v = *Card_GetData(arg0);
    unsigned int field = (v << 0xa) >> 0x17;
    if (field == 0x1ff) return 0;
    return (int)field * 10;
}
