typedef unsigned short u16;
struct S { u16 f0; u16 bit0:1; u16 rest:15; };
extern char data_ov002_022cf08c[];
extern int Ov002_CountFittingSlots(struct S *self);
int Ov002_AiUsesThunderCrash(struct S *self) {
    int p = Ov002_CountFittingSlots(self);
    int v = *(int *)(data_ov002_022cf08c + ((1 - self->bit0) & 1) * 0x868);
    return v <= p * 0x12c;
}
