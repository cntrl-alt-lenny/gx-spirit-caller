typedef unsigned char u8;
typedef signed short s16;
typedef struct BaseTen {
    u8 unk00[2];
    s16 power10;
    u8 used;
    u8 digitBytes[1];
} BaseTen;

int __less_dec(BaseTen *left, BaseTen *right) {
    int i;
    int n;
    int lb;
    int la;

    if (left->digitBytes[0] == 0) {
        return right->digitBytes[0] != 0;
    }
    if (right->digitBytes[0] == 0) {
        return 0;
    }
    if (left->power10 == right->power10) {
        la = left->used;
        lb = right->used;
        i = 0;
        n = la;
        if (la > lb) {
            n = lb;
        }
        for (; i < n; i++) {
            u8 y = right->digitBytes[i];
            u8 x = left->digitBytes[i];

            if (x < y) {
                return 1;
            }
            if (y < x) {
                return 0;
            }
        }
        if (n == la && i < lb) {
            do {
                if (right->digitBytes[i] != 0) {
                    return 1;
                }
                i++;
            } while (i < ((BaseTen *)right)->used);
        }
        return 0;
    }
    return left->power10 < right->power10;
}
