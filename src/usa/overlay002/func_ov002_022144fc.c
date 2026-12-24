struct Self022145ec {
    unsigned short card;
    unsigned short player : 1;
    unsigned short rest : 15;
};
struct State022145ec { char pad[0x5a8]; int state; };
extern struct State022145ec data_ov002_022ce1a8;
extern void func_ov002_021ae320(int a, int b);
extern void Ov002_OpenCardList(int a, int b, int c, int d);
extern void func_ov002_021afa84(void *p);
extern int *Ov002_GetChosenListCard(void);
extern int Ov002_AddDeckCardToHand(int a, int b);
extern void Ov002_QueueDeckShuffle(int arg0);
extern int Ov002_ListCards(int ctx, int card_id, int arg2);
extern void func_ov002_0226af64(int arg0);

int func_ov002_022144fc(struct Self022145ec *self) {
    switch (data_ov002_022ce1a8.state) {
    case 128:
        if (Ov002_ListCards(self->player, self->card, 0))
            return 127;
        func_ov002_021ae320(self->player, 21);
        return 120;
    case 127:
        if (self->card == 0x139d)
            Ov002_OpenCardList(self->player, 6, self->card, 0);
        else
            func_ov002_021afa84(0);
        return 126;
    case 126:
        Ov002_AddDeckCardToHand(self->player, (int)Ov002_GetChosenListCard());
        return 100;
    case 120:
        func_ov002_0226af64(1 - self->player);
        return 100;
    case 100:
        Ov002_QueueDeckShuffle(self->player);
        return 0;
    default:
        return 0;
    }
}

