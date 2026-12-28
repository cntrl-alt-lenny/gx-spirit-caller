struct RowFields {
    unsigned int id:13;
    unsigned int bit13:1;
    unsigned int pad:8;
    unsigned int fieldA:8;
    unsigned int pad2:2;
};
struct Self {
    unsigned short f0;
    unsigned short b0:1;
    unsigned short p5:5;
    unsigned short pad1:10;
    unsigned short pad2:6;
    unsigned short nine:9;
    unsigned short pad3:1;
};
extern char gOv002_Duel[];
extern char gOv002_Duel_SlotActive[];
struct Ov002Effect;
extern int Ov002_ResolveDestroyTarget(void *effect, void *arg);
int Ov002_ResolveDestroyTargetIfActive(struct Self *self, struct Ov002Effect *arg) {
    char *rowBase = gOv002_Duel + (self->b0 & 1) * 0x868 + 0x30;
    struct RowFields *row = (struct RowFields *)(rowBase + self->p5 * 20);
    if (self->nine != row->fieldA * 2 + row->bit13)
        return 0;
    if (*(unsigned short *)(gOv002_Duel_SlotActive + (self->b0 & 1) * 0x868 + self->p5 * 20) == 0)
        return 0;
    return Ov002_ResolveDestroyTarget(self, arg);
}


