/* Ov002_CanActivateJowgenTheSpiritualist: C-39f self-consumed — table[bit0]==0 ? 0 :
 * helper(bit0, 1) != 0. */
typedef unsigned short u16;
struct S { u16 f0; u16 bit0:1; u16 rest:15; };
extern char data_ov002_022cf178[];
extern int Ov002_GoesToGraveByOwnerAndKind(int bit0, int k);
int Ov002_CanActivateJowgenTheSpiritualist(struct S *self) {
    int v = *(int *)(data_ov002_022cf178 + (self->bit0 & 1) * 0x868);
    if (v == 0) return 0;
    return Ov002_GoesToGraveByOwnerAndKind(self->bit0, 1) != 0;
}
