typedef struct {
    unsigned char negative, unk01;
    short power10;
    unsigned char used, digitBytes[32];
} BaseTen;

extern int __must_round(BaseTen *, int);
extern void __dorounddecup(BaseTen *, int);

void __rounddec(BaseTen *p, int count) {
    int round;

    if (count <= 0) {
        return;
    }
    if (count >= p->used) {
        return;
    }
    round = __must_round(p, count);
    p->used = count;
    if (round < 0) {
        return;
    }
    __dorounddecup(p, count);
}
