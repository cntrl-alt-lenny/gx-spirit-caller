typedef struct {
    unsigned char negative, unk01;
    short power10;
    unsigned char used, digitBytes[32];
} BaseTen;

int __must_round(BaseTen *p, int n) {
    unsigned char value = p->digitBytes[n];
    unsigned char *cur = &p->digitBytes[n];
    unsigned char *end;

    if (value > 5) {
        return 1;
    }
    if (value < 5) {
        return -1;
    }
    end = p->digitBytes + p->used;
    for (++cur; cur < end; ++cur) {
        if (*cur != 0) {
            return 1;
        }
    }
    return (p->digitBytes[n - 1] & 1) ? 1 : -1;
}
