struct Self { unsigned short id; unsigned short side:1; unsigned short rest:15; };
extern char data_ov002_022ce288[];
extern char data_ov002_022d0e6c[];
extern void Ov002_QueueCommand(unsigned short a0, unsigned short a1, unsigned short a2, unsigned short a3);
extern void Ov002_QueueShowTargetAtDeckTop(int arg0);
extern void Ov002_QueueFlipDeckTopDisplay(int player);
extern void Ov002_QueueDeckShuffle(int arg0);
extern int Ov002_ListCards(int ctx, int card_id, int arg2);
extern void func_ov002_0226b054(int arg0);
extern void func_ov002_0226b094(int arg0, int arg1);
extern void func_ov002_0226b194(int arg0, int arg1, int arg2);
int Ov002_ResolveJadeInsectWhistle(struct Self *self) {
    switch (*(int *)(data_ov002_022ce288 + 0x5a8)) {
    case 0x80:
        if (!Ov002_ListCards(1 - self->side, self->id, 0)) return 0x78;
        func_ov002_0226b194(1 - self->side, self->id, 0);
        return 0x7f;
    case 0x7f:
        Ov002_QueueDeckShuffle(1 - self->side);
        Ov002_QueueCommand((unsigned short)(((1 - self->side) ? 0x8000 : 0) | 0x57), 0xd, *(unsigned short *)(data_ov002_022d0e6c + 0xb2), 0);
        Ov002_QueueFlipDeckTopDisplay(1 - self->side);
        Ov002_QueueShowTargetAtDeckTop(1 - self->side);
        Ov002_QueueFlipDeckTopDisplay(1 - self->side);
        return 0;
    case 0x78:
        func_ov002_0226b094(1 - self->side, self->id);
        return 0x77;
    case 0x77:
        func_ov002_0226b054(self->side);
        return 0x76;
    case 0x76:
        Ov002_QueueDeckShuffle(1 - self->side);
        return 0;
    default:
        return 0;
    }
}
