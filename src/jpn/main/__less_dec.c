typedef unsigned char u8;
typedef signed short s16;

typedef struct BaseTen {
    u8 unk00[2];
    s16 power10;
    u8 used;
    u8 digitBytes[1];
} BaseTen;

int __less_dec(BaseTen *a, BaseTen *b)
{
    int i;
    int n;
    int lb;
    int la;

    if (a->digitBytes[0] == 0) {
        return b->digitBytes[0] != 0;
    }
    if (b->digitBytes[0] == 0) {
        return 0;
    }
    if (a->power10 == b->power10) {
        la = a->used;
        lb = b->used;
        i = 0;
        n = la;
        if (la > lb) {
            n = lb;
        }
        for (; i < n; i++) {
            u8 y = b->digitBytes[i];
            u8 x = a->digitBytes[i];
            if (x < y) {
                return 1;
            }
            if (y < x) {
                return 0;
            }
        }
        if (n == la && i < lb) {
            do {
                if (b->digitBytes[i] != 0) {
                    return 1;
                }
                i++;
            } while (i < ((BaseTen *)b)->used);
        }
        return 0;
    }
    return a->power10 < b->power10;
}
