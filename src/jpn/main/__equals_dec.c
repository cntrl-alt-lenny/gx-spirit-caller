typedef unsigned char u8;
typedef short s16;
struct BaseTen {
    u8 negative;
    u8 unk01;
    s16 power10;
    u8 used;
    u8 digitBytes[32];
};
int __equals_dec(struct BaseTen *a, struct BaseTen *b) {
    int i;
    int n;
    if (a->digitBytes[0] == 0) return b->digitBytes[0] == 0;
    if (b->digitBytes[0] == 0) return a->digitBytes[0] == 0;
    if (a->power10 == b->power10) {
        n = a->used;
        i = 0;
        if (n > b->used) n = b->used;
        for (; i < n; i++) {
            if (a->digitBytes[i] != b->digitBytes[i]) return 0;
        }
        if (n == a->used) a = b;
        for (; i < ((volatile struct BaseTen *)a)->used; i++) {
            if (a->digitBytes[i] != 0) return 0;
        }
        return 1;
    }
    return 0;
}

