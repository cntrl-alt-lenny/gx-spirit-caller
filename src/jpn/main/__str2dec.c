/* Store up to 32 digits as values, starting with the most significant. */
typedef unsigned char u8;
typedef short s16;

struct BaseTen {
    u8  negative;     /* +0x0 */
    u8  unk01;
    s16 power10;       /* +0x2 */
    u8  used;       /* +0x4 */
    u8  digitBytes[1]; /* +0x5 */
};

extern void __dorounddecup(struct BaseTen *p, int len);

void __str2dec(struct BaseTen *p, const char *s, int exp) {
    int i = 0;

    p->power10 = (s16)exp;
    p->negative = 0;
    while (i < 0x20 && *s != 0) {
        char c = *s++;
        p->digitBytes[i] = (u8)(c - 0x30);
        i++;
    }
    p->used = (u8)i;

    if (*s == 0) {
        return;
    }
    if (*s < 5) {
        return;
    }
    if (*s <= 5) {
        char c2 = s[1];
        s++;
        if (c2 == 0) {
            goto chk;
        }
        for (;;) {
            if (c2 != 0x30) {
                goto round;
            }
            c2 = *++s;
            if (c2 == 0) {
                goto chk;
            }
        }
    chk:
        {
            u8 last = p->digitBytes[i - 1];
            if ((last & 1) == 0) {
                return;
            }
        }
    }
round:
    __dorounddecup(p, p->used);
}
