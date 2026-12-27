typedef unsigned char u8;
typedef short s16;
struct BaseTen {
    u8 negative;
    u8 unk01;
    s16 power10;
    u8 used;
    u8 digitBytes[32];
};

int __equals_dec(struct BaseTen *left, struct BaseTen *right) {
    int i;
    int n;

    if (left->digitBytes[0] == 0) {
        return right->digitBytes[0] == 0;
    }
    if (right->digitBytes[0] == 0) {
        return left->digitBytes[0] == 0;
    }
    if (left->power10 == right->power10) {
        n = left->used;
        i = 0;
        if (n > right->used) {
            n = right->used;
        }
        for (; i < n; i++) {
            if (left->digitBytes[i] != right->digitBytes[i]) {
                return 0;
            }
        }
        if (n == left->used) {
            left = right;
        }
        for (; i < ((volatile struct BaseTen *)left)->used; i++) {
            if (left->digitBytes[i] != 0) {
                return 0;
            }
        }
        return 1;
    }
    return 0;
}
