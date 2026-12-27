/* Ov002_CanActivateWingedKuribohLV10: C-39 — two global-word guards, then
 * helper(bit0, bit0, b1_5). */
typedef unsigned short u16;
struct Sacd8 { u16 f0; u16 bit0:1; u16 b1_5:5; u16 rest:10; };
extern char data_ov002_022d016c[];
extern int Ov002_CanTribute(int self, int player, int slot);
int Ov002_CanActivateWingedKuribohLV10(struct Sacd8 *self) {
    if (*(int *)(data_ov002_022d016c + 0xcec) == self->bit0) return 0;
    if (*(int *)(data_ov002_022d016c + 0xcf8) != 3) return 0;
    return Ov002_CanTribute(self->bit0, self->bit0, self->b1_5);
}
