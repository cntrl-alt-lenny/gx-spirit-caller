typedef unsigned short u16;
struct Self { u16 id; u16 player:1; u16 :15; };
struct Card { unsigned int id:13; unsigned int flag:1; unsigned int :8; unsigned int kind:8; unsigned int :2; };
extern char data_ov002_022ce288[];
extern char data_ov002_022d016c[];
extern int data_ov002_022cd744[];
extern void func_ov002_021ae400(int a, int b);
extern int Ov002_AskYesNo(int x);
extern void Ov002_OpenCardList(int player, int phase, int card, int arg);
extern int *Ov002_GetChosenListCard(void);
extern int Ov002_CountFaceUpCards(int arg0);
extern void Ov002_QueueCommand(u16 a, u16 b, u16 c, u16 d);
extern int Ov002_AddDeckCardToHand(int a, int b);
extern void Ov002_QueueFlipDeckTopDisplay(int player);
extern void Ov002_QueueDeckShuffle(int arg0);
extern void Ov002_QueueWait(int arg0);
extern int Ov002_ListCards(int ctx, int card_id, int arg2);
extern void func_ov002_0226b054(int arg0);
extern void func_ov002_0226b0d0(int arg0, int arg1, int arg2);
int func_ov002_0222548c(struct Self *self) {
    switch (*(int *)(data_ov002_022ce288 + 0x5a8)) {
    case 128:
        if (Ov002_ListCards(self->player, self->id, 0) == 0) {
            func_ov002_021ae400(self->player, 13);
            return 120;
        } else {
            func_ov002_021ae400(self->player, 94);
            return 127;
        }
    case 127:
        Ov002_OpenCardList(self->player, 6, self->id, 0);
        return 126;
    case 126:
        func_ov002_0226b0d0(1 - self->player, self->id, ((struct Card *)Ov002_GetChosenListCard())->id);
        return 125;
    case 125:
        if (Ov002_CountFaceUpCards(0x159d)) {
            if (data_ov002_022cd744[self->player] == 1)
                *(int *)(data_ov002_022d016c + 0xd44) = 1;
            else
                Ov002_AskYesNo(0x131);
        } else {
            *(int *)(data_ov002_022d016c + 0xd44) = 0;
        }
        return 124;
    case 124:
        if (*(int *)(data_ov002_022d016c + 0xd44)) {
            Ov002_AddDeckCardToHand(self->player, Ov002_GetChosenListCard());
        } else {
            int flag;
            struct Card *card;
            Ov002_QueueDeckShuffle(self->player);
            flag = self->player ? 0x8000 : 0;
            card = (struct Card *)Ov002_GetChosenListCard();
            Ov002_QueueCommand((u16)(flag | 0x57), 13, (u16)(((struct Card *)Ov002_GetChosenListCard())->kind * 2 + card->flag), 0);
            Ov002_QueueFlipDeckTopDisplay(self->player);
            Ov002_QueueWait(30);
            Ov002_QueueFlipDeckTopDisplay(self->player);
            return 0;
        }
        return 100;
    case 120:
        func_ov002_0226b054(1 - self->player);
        return 100;
    case 100:
        Ov002_QueueDeckShuffle(self->player);
        return 1;
    default:
        return 0;
    }
}
