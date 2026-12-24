typedef unsigned short u16;
struct Self { u16 id; u16 side:1, pad:13, flag:1, tail:1; };
extern char data_ov002_022ce1a8[];
extern char data_ov002_022cf09c[];
extern int func_ov002_0223f5dc(struct Self *self);
extern int Ov002_ListCards(int ctx, int card_id, int arg2);
extern void func_ov002_021ae320(int a, int b);
extern void Ov002_OpenCardList(int player, int phase, int card, int arg);
extern int *Ov002_GetChosenListCard(void);
extern int Ov002_AddDeckCardToHand(int a, int b);
extern void func_ov002_0226af64(int arg0);
extern void Ov002_QueueDeckShuffle(int arg0);
int func_ov002_02211208(struct Self *self, int unused1) {
    int player = self->side ^ self->flag;
    switch (*(int *)(data_ov002_022ce1a8 + 0x5a8)) {
    case 0x80:
        if (*(int *)(data_ov002_022cf09c + (self->side & 1) * 0x868) == 0) return 0;
        if (Ov002_ListCards(player, self->id, func_ov002_0223f5dc(self)) == 0) {
            func_ov002_021ae320(player, 0x15);
            return 0x78;
        } else {
            func_ov002_021ae320(player, 0x33);
            return 0x7e;
        }
    case 0x7e:
        Ov002_OpenCardList(player, 6, self->id, func_ov002_0223f5dc(self));
        return 0x7d;
    case 0x7d:
        Ov002_AddDeckCardToHand(player, Ov002_GetChosenListCard());
        return 0x64;
    case 0x78:
        func_ov002_0226af64(1-player);
        return 0x64;
    case 0x64:
        Ov002_QueueDeckShuffle(player);
        return 0;
    }
    return 0;
}
