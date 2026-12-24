/* Card_GetDefence: clone of Card_GetAttack with shift 0x1 instead of 0xa
 * (extracts bits 22..30 instead of 13..21).
 */

extern unsigned int *Card_GetData(int);

int Card_GetDefence(int arg0) {
    unsigned int v = *Card_GetData(arg0);
    unsigned int field = (v << 0x1) >> 0x17;
    if (field == 0x1ff) return 0;
    return (int)field * 10;
}
