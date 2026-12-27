/* Ov002_CanActivateOverDestiny: C-39f bit-0-indexed table lookup (gotcha 14).
 * 3-arg/2-arg helper keeps self+arg1 live -> index to ip/r2/r3;
 * explicit (bit0 & 1) reproduces the redundant `and #1`.
 */
typedef unsigned short u16;
struct S0220e2f0 { u16 f0; u16 bit0:1; u16 rest:15; };
extern char data_ov002_022cf17c[];
extern int Ov002_CanActivateSpecialSummonFromList(struct S0220e2f0 *effect, int arg1);
int Ov002_CanActivateOverDestiny(struct S0220e2f0 *self, int arg1) {
    unsigned int v = *(unsigned int *)(data_ov002_022cf17c + (self->bit0 & 1) * 0x868);
    if (v == 0) return 0;
    return Ov002_CanActivateSpecialSummonFromList(self, arg1) != 0;
}
