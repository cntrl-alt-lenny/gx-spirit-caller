struct Self {
    unsigned short f0;
    struct { unsigned short bit0:1; unsigned short rest:15; } f2;
};
struct State { char pad[0x5a8]; int state; };
struct Word { unsigned int pad:13; unsigned int bit:1; unsigned int pad2:8; unsigned int value:8; unsigned int top:2; };
extern struct State data_ov002_022ce1a8;
extern int Ov002_ListCards(int ctx, int card_id, int arg2);
extern void func_ov002_021ae320(int a, int b);
extern void Ov002_OpenCardList(int a, int b, int c, int d);
extern int *Ov002_GetChosenListCard(void);
extern void Ov002_QueueRemoveFromPlayByDeckCopy(int arg0, int arg1, int arg2);
extern void Ov002_AddPlayerEffect(int self, int a, int b, int c);
extern void Ov002_QueueDeckShuffle(int arg0);
int Ov002_ResolveSealedGoldCoffer(struct Self *self) {
    struct Word *p;
    unsigned int v;
    switch (data_ov002_022ce1a8.state) {
    case 0x80:
        if (Ov002_ListCards(self->f2.bit0, self->f0, 0) == 0) return 0;
        func_ov002_021ae320(self->f2.bit0, 0x5e);
        return 0x7f;
    case 0x7f:
        Ov002_OpenCardList(self->f2.bit0, 6, self->f0, 0);
        return 0x7e;
    case 0x7e:
        p = (struct Word *)Ov002_GetChosenListCard();
        v = ((struct Word *)Ov002_GetChosenListCard())->value * 2 + p->bit;
        Ov002_QueueRemoveFromPlayByDeckCopy(self->f2.bit0, v, 0);
        Ov002_AddPlayerEffect(self->f2.bit0, self->f0, 0x41, (unsigned short)v);
        Ov002_QueueDeckShuffle(self->f2.bit0);
        return 0;
    default:
        return 0;
    }
}
