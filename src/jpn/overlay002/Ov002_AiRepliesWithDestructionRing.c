typedef unsigned short u16;
struct S { u16 f0; u16 bit0:1; u16 rest:15; };
extern char data_ov002_022cf08c[];
extern int Ov002_CountMonsters(int bit0);
int Ov002_AiRepliesWithDestructionRing(struct S *self) {
    int v1 = *(int *)(data_ov002_022cf08c + (self->bit0 & 1) * 0x868);
    int v2;
    if (v1 <= 0x3e8) return 0;
    v2 = *(int *)(data_ov002_022cf08c + ((1 - self->bit0) & 1) * 0x868);
    if (v2 <= 0x3e8) return 1;
    return Ov002_CountMonsters(self->bit0) > 2;
}
