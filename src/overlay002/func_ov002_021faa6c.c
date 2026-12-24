typedef struct {
    unsigned short w0;
    unsigned short bit0 : 1;
    unsigned short pad1 : 15;
    char pad2[16];
    int field14;
} S021faa6c;

extern int Ov002_GetSlotEffectValue(int, int, unsigned short);
extern void Ov002_QueueRemoveSlotEffect(int, int, unsigned short, int);

int func_ov002_021faa6c(S021faa6c *p) {
    p->field14 = Ov002_GetSlotEffectValue(p->bit0, 11, p->w0);
    Ov002_QueueRemoveSlotEffect(p->bit0, 11, p->w0, 0);
    return 1;
}
