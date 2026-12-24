struct Self { unsigned short id; unsigned short side:1; unsigned short rest:15; };
extern char data_ov002_022ce1a8[];
extern char data_ov002_022d0d8c[];
extern void Ov002_QueueCommand(unsigned short a0, unsigned short a1, unsigned short a2, unsigned short a3);
extern void Ov002_QueueShowTargetAtDeckTop(int arg0);
extern void Ov002_QueueFlipDeckTopDisplay(int player);
extern void Ov002_QueueDeckShuffle(int arg0);
extern int Ov002_ListCards(int ctx, int card_id, int arg2);
extern void func_ov002_0226af64(int arg0);
extern void func_ov002_0226afa4(int arg0, int arg1);
extern void func_ov002_0226b0a4(int arg0, int arg1, int arg2);
int Ov002_ResolveJadeInsectWhistle(struct Self *self) {
    switch (*(int *)(data_ov002_022ce1a8 + 0x5a8)) {
    case 0x80:
        if (!Ov002_ListCards(1 - self->side, self->id, 0)) return 0x78;
        func_ov002_0226b0a4(1 - self->side, self->id, 0);
        return 0x7f;
    case 0x7f:
        Ov002_QueueDeckShuffle(1 - self->side);
        Ov002_QueueCommand((unsigned short)(((1 - self->side) ? 0x8000 : 0) | 0x57), 0xd, *(unsigned short *)(data_ov002_022d0d8c + 0xb2), 0);
        Ov002_QueueFlipDeckTopDisplay(1 - self->side);
        Ov002_QueueShowTargetAtDeckTop(1 - self->side);
        Ov002_QueueFlipDeckTopDisplay(1 - self->side);
        return 0;
    case 0x78:
        func_ov002_0226afa4(1 - self->side, self->id);
        return 0x77;
    case 0x77:
        func_ov002_0226af64(self->side);
        return 0x76;
    case 0x76:
        Ov002_QueueDeckShuffle(1 - self->side);
        return 0;
    default:
        return 0;
    }
}
