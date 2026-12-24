/* Card_GetDefenceOrUnknown: clone of Card_GetAttack with shift 0x1 + saturate-to-0xffff
 * variant.
 */

extern unsigned int *Card_GetData(int);

int Card_GetDefenceOrUnknown(int arg0) {
    unsigned int v = *Card_GetData(arg0);
    unsigned int field = (v << 0x1) >> 0x17;
    if (field == 0x1ff) return 0xffff;
    return (int)field * 10;
}
