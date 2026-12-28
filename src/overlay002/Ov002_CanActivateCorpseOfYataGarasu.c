/* Ov002_CanActivateCorpseOfYataGarasu: C-39f bit0-indexed 0x868-table -> v != 0 ? 2 : 0. */
typedef unsigned short u16;
struct S02208448 { u16 f0; u16 bit0:1; u16 rest:15; };
extern char gOv002_Duel_DeckCount[];
int Ov002_CanActivateCorpseOfYataGarasu(struct S02208448 *self) {
    int v = *(int *)(gOv002_Duel_DeckCount + (self->bit0 & 1) * 0x868);
    return v != 0 ? 2 : 0;
}
