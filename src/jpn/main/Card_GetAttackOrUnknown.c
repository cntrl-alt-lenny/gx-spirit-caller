/* Card_GetAttackOrUnknown: clone of Card_GetAttack with saturate-to-0xffff variant.
 * When field == 0x1ff, returns 0x1ff + 0xfe00 = 0xffff (addeq form).
 */

extern unsigned int *Card_GetData(int);

int Card_GetAttackOrUnknown(int arg0) {
    unsigned int v = *Card_GetData(arg0);
    unsigned int field = (v << 0xa) >> 0x17;
    if (field == 0x1ff) return 0xffff;
    return (int)field * 10;
}
