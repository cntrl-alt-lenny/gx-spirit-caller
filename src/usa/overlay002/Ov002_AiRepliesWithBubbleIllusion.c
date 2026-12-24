typedef unsigned short u16;
struct S867c { u16 f0; u16 bit0:1; u16 rest:15; };
extern char data_ov002_022d008c[];
extern int Ov002_CountInHandByType(int bit0, int k);
int Ov002_AiRepliesWithBubbleIllusion(struct S867c *self) {
    if (*(int *)(data_ov002_022d008c + 0xcec) != 1 - self->bit0) return 0;
    if (*(unsigned int *)(data_ov002_022d008c + 0xcf8) >= 3) return 0;
    return Ov002_CountInHandByType(self->bit0, 0x17) != 0;
}
