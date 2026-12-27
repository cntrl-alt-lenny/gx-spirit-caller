/* Ov002_CanActivateSendUmiWithHandOption: C-39f — pre() guard, then table[bit0]!=0 ? 2 :
 * (table[1-bit0]!=0 ? 2 : 1). */
typedef unsigned short u16;
struct S { u16 f0; u16 bit0:1; u16 rest:15; };
extern char data_ov002_022cf178[];
extern int Ov002_CanActivateSendFaceUpUmi(struct S *self);
int Ov002_CanActivateSendUmiWithHandOption(struct S *self) {
    if (Ov002_CanActivateSendFaceUpUmi(self) == 0) return 0;
    if (*(unsigned int *)(data_ov002_022cf178 + (self->bit0 & 1) * 0x868) != 0) return 2;
    return (*(unsigned int *)(data_ov002_022cf178 + ((1 - self->bit0) & 1) * 0x868) != 0) ? 2 : 1;
}
