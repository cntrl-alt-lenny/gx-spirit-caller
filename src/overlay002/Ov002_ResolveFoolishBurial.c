struct Card { unsigned short id; unsigned short side : 1; unsigned short rest : 15; };
struct State { char pad[0x5a8]; int mode; };
struct Packed { unsigned int low : 13; unsigned int flag : 1; unsigned int middle : 8; unsigned int index : 8; unsigned int high : 2; };
extern struct State data_ov002_022ce288;
extern void func_ov002_021ae400(int a, int b);
extern void Ov002_OpenCardList(int a, int b, int c, int d);
extern int *Ov002_GetChosenListCard(void);
extern void Ov002_QueueRemoveFromPlayOrSendToGrave(int arg0, int idx, int arg2);
extern void Ov002_QueueDeckShuffle(int arg0);
extern void func_ov002_02244fe4(int a, int b);
extern int Ov002_ListCards(int ctx, int card_id, int arg2);
extern void func_ov002_0226b054(int arg0);
int Ov002_ResolveFoolishBurial(struct Card *c) {
    struct Packed *p;
    switch (data_ov002_022ce288.mode) {
    case 0x80:
        if (Ov002_ListCards(c->side, c->id, 0) == 0) {
            func_ov002_021ae400(c->side, 0xd);
            return 0x7e;
        } else {
            Ov002_OpenCardList(c->side, 6, c->id, 0);
            return 0x7f;
        }
    case 0x7f:
        p = (struct Packed *)Ov002_GetChosenListCard();
        Ov002_QueueRemoveFromPlayOrSendToGrave(c->side, ((struct Packed *)Ov002_GetChosenListCard())->index * 2 + p->flag, 0);
        return 0x7d;
    case 0x7e:
        func_ov002_0226b054(1 - c->side);
        return 0x7d;
    case 0x7d:
        Ov002_QueueDeckShuffle(c->side);
        func_ov002_02244fe4(0x24, 0);
        return 0;
    }
    return 0;
}
