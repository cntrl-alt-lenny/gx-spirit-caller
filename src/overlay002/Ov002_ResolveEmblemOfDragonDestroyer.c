struct Self { unsigned short id; unsigned short side:1; };
extern char data_ov002_022ce288[];
extern void func_ov002_021ae400(int a, int b);
extern void Ov002_OpenCardList(int a, int b, int c, int d);
extern int *Ov002_GetChosenListCard(void);
extern int func_ov002_021afba0(void);
extern int func_ov002_021d7d0c(struct Self *, int, int *);
extern int Ov002_AddDeckCardToHand(int a, int b);
extern void Ov002_QueueDeckShuffle(int);
extern int Ov002_ListCards(int ctx, int card_id, int arg2);
extern void func_ov002_0226b054(int);
int Ov002_ResolveEmblemOfDragonDestroyer(struct Self *self) {
    switch (*(int *)(data_ov002_022ce288 + 0x5a8)) {
    case 128:
        if (Ov002_ListCards(self->side, self->id, 0) == 0) {
            func_ov002_021ae400(self->side, 0x15);
            return 120;
        } else {
            func_ov002_021ae400(self->side, 0x37);
            return 126;
        }
    case 126:
        Ov002_OpenCardList(self->side, 6, self->id, 0);
        return 125;
    case 125:
        switch (func_ov002_021afba0()) {
        case 13: Ov002_AddDeckCardToHand(self->side, Ov002_GetChosenListCard()); break;
        case 14: func_ov002_021d7d0c(self, self->side, Ov002_GetChosenListCard()); break;
        }
        return 100;
    case 120:
        func_ov002_0226b054(1 - self->side);
        return 100;
    case 100:
        Ov002_QueueDeckShuffle(self->side);
        return 0;
    }
    return 0;
}

