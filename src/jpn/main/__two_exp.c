typedef unsigned char u8;
typedef short s16;
struct BaseTen {
    u8 negative;
    u8 unk01;
    s16 power10;
    u8 used;
    u8 digitBytes[32];
};
extern void __str2dec(struct BaseTen *p, const char *s, int exp);
extern void __timesdec(struct BaseTen *product, const struct BaseTen *left,
        const struct BaseTen *right);
extern const char data_02102a68[], data_02102a98[], data_02102ac0[], data_02102ad8[];
extern const char data_02102ae8[], data_02102af0[], data_02102af8[], data_02102b00[],
    data_02102b08[], data_02102b0c[], data_02102b10[], data_02102b14[], data_02102b18[],
    data_02102b1c[], data_02102b20[], data_02102b24[], data_02102b28[], data_02102b2c[],
    data_02102b30[], data_02102b34[], data_02102b38[];

void __two_exp(struct BaseTen *p, int n) {
    struct BaseTen b, a;

    switch (n) {
    case - 64:
        __str2dec(p, data_02102a68, -20);
        return;
    case - 53:
        __str2dec(p, data_02102a98, -16);
        return;
    case - 32:
        __str2dec(p, data_02102ac0, -10);
        return;
    case - 16:
        __str2dec(p, data_02102ad8, -5);
        return;
    case - 8:
        __str2dec(p, data_02102ae8, -3);
        return;
    case - 7:
        __str2dec(p, data_02102af0, -3);
        return;
    case - 6:
        __str2dec(p, data_02102af8, -2);
        return;
    case - 5:
        __str2dec(p, data_02102b00, -2);
        return;
    case - 4:
        __str2dec(p, data_02102b08, -2);
        return;
    case - 3:
        __str2dec(p, data_02102b0c, -1);
        return;
    case - 2:
        __str2dec(p, data_02102b10, -1);
        return;
    case - 1:
        __str2dec(p, data_02102b14, -1);
        return;
    case 0:
        __str2dec(p, data_02102b18, 0);
        return;
    case 1:
        __str2dec(p, data_02102b1c, 0);
        return;
    case 2:
        __str2dec(p, data_02102b20, 0);
        return;
    case 3:
        __str2dec(p, data_02102b24, 0);
        return;
    case 4:
        __str2dec(p, data_02102b28, 1);
        return;
    case 5:
        __str2dec(p, data_02102b2c, 1);
        return;
    case 6:
        __str2dec(p, data_02102b30, 1);
        return;
    case 7:
        __str2dec(p, data_02102b34, 2);
        return;
    case 8:
        __str2dec(p, data_02102b38, 2);
        return;
    }
    __two_exp(&b, (n + (int)(((unsigned)n & 0x80000000) >> 31)) >> 1);
    __timesdec(p, &b, &b);
    if (!(n & 1)) {
        return;
    }
    a = *p;
    if (n > 0) {
        __str2dec(&b, data_02102b1c, 0);
    } else {
        __str2dec(&b, data_02102b14, -1);
    }
    __timesdec(p, &a, &b);
}
