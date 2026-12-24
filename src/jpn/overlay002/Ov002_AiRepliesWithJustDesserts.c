typedef unsigned short u16;
struct S { u16 f0; u16 bit0:1; u16 rest:15; };
extern char data_ov002_022cf08c[];
extern int Ov002_CountMonsters(int n);
int Ov002_AiRepliesWithJustDesserts(struct S *self) {
    int n = 1 - self->bit0;
    int h1 = Ov002_CountMonsters(n);
    int v = *(int *)(data_ov002_022cf08c + (n & 1) * 0x868);
    if (h1 * 0x1f4 >= v) return 1;
    return Ov002_CountMonsters(n) > 1;
}
