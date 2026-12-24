extern char data_ov002_022cf08c[];
extern int func_ov002_021f3368(void *self);
extern int func_ov002_021f4994(void *self, int arg);
extern void Ov002_QueueLoseLifePointsAsCost(int player, int n);

struct Card {
    unsigned short pad0;
    unsigned short a : 1;
    unsigned short pad1 : 13;
    unsigned short b : 1;
    unsigned short pad2 : 1;
};

int func_ov002_021f4d04(struct Card *self, int arg) {
    int player = self->a ^ self->b;
    int n = func_ov002_021f3368(self);
    int r;
    if (*(int *)(data_ov002_022cf08c + (player & 1) * 0x868) <= n) return -1;
    r = func_ov002_021f4994(self, arg);
    if (r == 1) Ov002_QueueLoseLifePointsAsCost(player, n);
    return r;
}
