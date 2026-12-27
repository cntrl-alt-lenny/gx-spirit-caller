/* Ov002_CanActivateCardShuffle: C-39f — pre() guard, then table[bit0]!=0 ? 1 :
 * table[1-bit0]!=0. */
typedef unsigned short u16;
struct S { u16 f0; u16 bit0:1; u16 rest:15; };
extern char data_ov002_022cf17c[];
extern int Ov002_CanActivateOncePerTurn(struct S *effect, int);
int Ov002_CanActivateCardShuffle(struct S *self, int arg1) {
    if (Ov002_CanActivateOncePerTurn(self, arg1) == 0) return 0;
    if (*(unsigned int *)(data_ov002_022cf17c + (self->bit0 & 1) * 0x868) != 0) return 1;
    return *(unsigned int *)(data_ov002_022cf17c + ((1 - self->bit0) & 1) * 0x868) != 0;
}
