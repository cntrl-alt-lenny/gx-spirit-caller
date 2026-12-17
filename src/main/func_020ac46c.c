extern unsigned int func_020b3a7c(unsigned int, unsigned int);
extern unsigned short data_020c3754[];
extern unsigned char data_020c36d4[];

typedef int (*GetcFn)(void *, int, int);

static inline int IsSpace(int c) {
    return (c < 0 || c >= 128) ? 0 : (data_020c3754[c] & 0x100);
}

static inline int IsDigit(int c) {
    return (c < 0 || c >= 128) ? 0 : (data_020c3754[c] & 0x8);
}

static inline int IsAlpha(int c) {
    return (c < 0 || c >= 128) ? 0 : (data_020c3754[c] & 0x1);
}

static inline int ToUpper(int c) {
    return (c < 0 || c >= 128) ? c : data_020c36d4[c];
}

unsigned int func_020ac46c(int base, int limit, GetcFn fn, void *src, int *consumed, int *negative, int *overflow) {
    int state = 1;
    int count = 0;
    int spaces = 0;
    unsigned int value = 0;
    unsigned int cutoff = 0;
    int c;

    *negative = *overflow = 0;

    if (base < 0 || base == 1 || base > 36 || limit < 1) {
        state = 0x40;
    } else {
        count++;
        c = fn(src, 0, 0);
    }

    if (base != 0) {
        cutoff = func_020b3a7c(0xffffffff, base);
    }

    while (count <= limit && c != -1 && !(state & 0x60)) {
        switch (state) {
        case 1:
            if (IsSpace(c)) {
                c = fn(src, 0, 0);
                spaces++;
                break;
            }
            if (c == '+') {
                count++;
                c = fn(src, 0, 0);
            } else if (c == '-') {
                count++;
                c = fn(src, 0, 0);
                *negative = 1;
            }
            state = 2;
            break;

        case 2:
            if ((base == 0 || base == 16) && c == '0') {
                state = 4;
                count++;
                c = fn(src, 0, 0);
                break;
            }
            state = 8;
            break;

        case 4:
            if (c == 'X' || c == 'x') {
                base = 16;
                state = 8;
                count++;
                c = fn(src, 0, 0);
                break;
            }
            if (base == 0) {
                base = 8;
            }
            state = 16;
            break;

        case 8:
        case 16:
            if (base == 0) {
                base = 10;
            }
            if (cutoff == 0) {
                cutoff = func_020b3a7c(0xffffffff, base);
            }
            if (IsDigit(c)) {
                if ((c -= '0') >= base) {
                    if (state == 16) {
                        state = 0x20;
                    } else {
                        state = 0x40;
                    }
                    c += '0';
                    break;
                }
            } else if (!IsAlpha(c) || ToUpper(c) - 55 >= base) {
                if (state == 16) {
                    state = 0x20;
                } else {
                    state = 0x40;
                }
                break;
            } else {
                c = ToUpper(c) - 55;
            }
            if (value > cutoff) {
                *overflow = 1;
            }
            value *= base;
            if (c > 0xffffffff - value) {
                *overflow = 1;
            }
            value += c;
            state = 16;
            count++;
            c = fn(src, 0, 0);
            break;
        }
    }

    if (!(state & 0x34)) {
        value = 0;
        *consumed = 0;
    } else {
        *consumed = count - 1 + spaces;
    }
    fn(src, c, 1);
    return value;
}
