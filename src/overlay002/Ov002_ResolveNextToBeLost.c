typedef unsigned short u16;
struct node { u16 id; u16 side:1; u16 rest:15; char pad[6]; u16 card; };
struct Node;
struct state { char pad[0x5a8]; int state; };
struct row { unsigned int id:13; unsigned int bit:1; unsigned int pad:8; unsigned int hi:8; unsigned int rest:2; };
extern struct state data_ov002_022ce288;
extern int Card_GetDeckLimit(int id);
extern int Card_IsFusion(int unused0);
extern void func_ov002_021ae400(int a, int b);
extern void Ov002_OpenCardList(int a, int b, int c, int d);
extern int *Ov002_GetChosenListCard(void);
extern int Ov002_GetSlotCardId(int a, int b);
extern int Ov002_CountOwnedOnFieldAndInGrave(int a, int b);
extern void Ov002_QueueRemoveFromPlayOrSendToGrave(int arg0, int idx, int arg2);
extern void Ov002_QueueDeckShuffle(int arg0);
extern u16 Ov002_GetTargetSlot(struct node *arg0, int arg1);
extern int Ov002_IsTargetStillThere(struct Node *self, int idx, int *out);
extern int func_ov002_0223f6c4(struct node *self);
extern int Ov002_ListCards(int ctx, int card_id, int arg2);
extern int func_ov002_0225764c(int arg0, int arg1, int arg2);
extern void func_ov002_0226b054(int arg0);
int Ov002_ResolveNextToBeLost(struct node *self) {
    switch (data_ov002_022ce288.state) {
    case 128: {
        int val, lo, hi;
        if (Ov002_IsTargetStillThere((struct Node *)self, 0, 0) != 0) {
            val = Ov002_GetTargetSlot(self, 0);
            lo = val & 0xff;
            hi = (((u16)val) >> 8) & 0xff;
            if (func_ov002_0225764c((int)self, lo, hi) != 0) {
                self->card = Ov002_GetSlotCardId(lo, hi);
                val = func_ov002_0223f6c4(self);
                if (Ov002_ListCards(self->side, self->id, val) == 0) {
                    if (Card_IsFusion(self->card) != 0) return 0;
                    func_ov002_021ae400(self->side, 0xd);
                    return 120;
                } else {
                    func_ov002_021ae400(self->side, 0x3a);
                    return 126;
                }
            }
        }
        return 0;
    }
    case 126: {
        int val = func_ov002_0223f6c4(self);
        Ov002_OpenCardList(self->side, 6, self->id, val);
        return 125;
    }
    case 125: {
        struct row *p = (struct row *)Ov002_GetChosenListCard();
        struct row *q = (struct row *)Ov002_GetChosenListCard();
        Ov002_QueueRemoveFromPlayOrSendToGrave(self->side, q->hi * 2 + p->bit, 0);
        return 100;
    }
    case 120: {
        int count = Ov002_CountOwnedOnFieldAndInGrave(self->side, self->card);
        if (count < Card_GetDeckLimit(self->card)) func_ov002_0226b054(1 - self->side);
        return 100;
    }
    case 100:
        if (Card_IsFusion(self->card) == 0) Ov002_QueueDeckShuffle(self->side);
        return 0;
    default: return 0;
    }
}
