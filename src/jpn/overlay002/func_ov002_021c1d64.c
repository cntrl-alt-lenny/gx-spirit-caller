/* func_ov002_021c1d64: dispatch on a0's card kind (f0). Kind 0x17 always
 * forwards to Ov002_IsUnaffectedByTrap. Kind 0x16, or any kind whose (f2>>1)&0x1f
 * field falls in [5,0xa) AND Card_IsMonster(f0) is nonzero, forwards to
 * Ov002_IsUnaffectedBySpell. Both forwards pass the "orientation differs" flag
 * (a1 != (f2 & 1)). Anything else returns 0. */
typedef struct {
    unsigned short f0;
    unsigned short flag0 : 1;   /* bit 0 of f2 */
    unsigned short field : 5;   /* bits 1-5 of f2 */
    unsigned short       : 10;  /* bits 6-15 of f2, unused here */
} Card021c1e44;

extern int Card_GetType(unsigned short id);
extern int Card_IsMonster(unsigned short id);
extern int Ov002_IsUnaffectedByTrap(int a1, int a2, int flag);
extern int Ov002_IsUnaffectedBySpell(int a1, int a2, int flag);

int func_ov002_021c1d64(Card021c1e44 *a0, int a1, int a2)
{
    if (Card_GetType(a0->f0) == 0x17) {
        return Ov002_IsUnaffectedByTrap(a1, a2, a1 != a0->flag0);
    }

    if (Card_GetType(a0->f0) != 0x16) {
        if (a0->field < 5) {
            goto return_zero;
        }
        if (a0->field >= 0xa) {
            goto return_zero;
        }
        if (Card_IsMonster(a0->f0) == 0) {
            goto return_zero;
        }
    }

    return Ov002_IsUnaffectedBySpell(a1, a2, a1 != a0->flag0);

return_zero:
    return 0;
}
