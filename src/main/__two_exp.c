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
extern const char data_02102b48[], data_02102b78[], data_02102ba0[], data_02102bb8[];
extern const char data_02102bc8[], data_02102bd0[], data_02102bd8[], data_02102be0[],
    data_02102be8[], data_02102bec[], data_02102bf0[], data_02102bf4[], data_02102bf8[],
    data_02102bfc[], data_02102c00[], data_02102c04[], data_02102c08[], data_02102c0c[],
    data_02102c10[], data_02102c14[], data_02102c18[];

void __two_exp(struct BaseTen *p, int n) {
    struct BaseTen b, a;

    switch (n) {
    case - 64:
        __str2dec(p, data_02102b48, -20);
        return;
    case - 53:
        __str2dec(p, data_02102b78, -16);
        return;
    case - 32:
        __str2dec(p, data_02102ba0, -10);
        return;
    case - 16:
        __str2dec(p, data_02102bb8, -5);
        return;
    case - 8:
        __str2dec(p, data_02102bc8, -3);
        return;
    case - 7:
        __str2dec(p, data_02102bd0, -3);
        return;
    case - 6:
        __str2dec(p, data_02102bd8, -2);
        return;
    case - 5:
        __str2dec(p, data_02102be0, -2);
        return;
    case - 4:
        __str2dec(p, data_02102be8, -2);
        return;
    case - 3:
        __str2dec(p, data_02102bec, -1);
        return;
    case - 2:
        __str2dec(p, data_02102bf0, -1);
        return;
    case - 1:
        __str2dec(p, data_02102bf4, -1);
        return;
    case 0:
        __str2dec(p, data_02102bf8, 0);
        return;
    case 1:
        __str2dec(p, data_02102bfc, 0);
        return;
    case 2:
        __str2dec(p, data_02102c00, 0);
        return;
    case 3:
        __str2dec(p, data_02102c04, 0);
        return;
    case 4:
        __str2dec(p, data_02102c08, 1);
        return;
    case 5:
        __str2dec(p, data_02102c0c, 1);
        return;
    case 6:
        __str2dec(p, data_02102c10, 1);
        return;
    case 7:
        __str2dec(p, data_02102c14, 2);
        return;
    case 8:
        __str2dec(p, data_02102c18, 2);
        return;
    }
    __two_exp(&b, (n + (int)(((unsigned)n & 0x80000000) >> 31)) >> 1);
    __timesdec(p, &b, &b);
    if (!(n & 1)) {
        return;
    }
    a = *p;
    if (n > 0) {
        __str2dec(&b, data_02102bfc, 0);
    } else {
        __str2dec(&b, data_02102bf4, -1);
    }
    __timesdec(p, &a, &b);
}
