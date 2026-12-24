/* Ov002_AiUsesBigEvolutionPill: C-39f self-consumed — if bit17 of table[bit0]
 * set return 0; else helper(bit0, 5) != 0. */
typedef unsigned short u16;
struct S { u16 f0; u16 bit0:1; u16 rest:15; };
extern char data_ov002_022cf288[];
extern int Ov002_CountInHandAtOrAboveLevel(int bit0, int k);
int Ov002_AiUsesBigEvolutionPill(struct S *self) {
    unsigned int v = *(unsigned int *)(data_ov002_022cf288 + (self->bit0 & 1) * 0x868);
    if ((v >> 17) & 1) return 0;
    return Ov002_CountInHandAtOrAboveLevel(self->bit0, 5) != 0;
}
