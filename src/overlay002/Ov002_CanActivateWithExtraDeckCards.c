/* Ov002_CanActivateWithExtraDeckCards: C-39f bit0-indexed 0x868-table -> v != 0. */
typedef unsigned short u16;
struct S021ff91c { u16 f0; u16 bit0:1; u16 rest:15; };
extern char gOv002_Duel_ExtraCount[];
int Ov002_CanActivateWithExtraDeckCards(struct S021ff91c *self) {
    int v = *(int *)(gOv002_Duel_ExtraCount + (self->bit0 & 1) * 0x868);
    return v != 0;
}
