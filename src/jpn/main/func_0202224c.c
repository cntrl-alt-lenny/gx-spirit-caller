extern int func_0202246c(void *base, int mode, int val);
extern int func_0202220c(void *p, int idx, unsigned int v);
extern int func_020221e0(unsigned int idx, unsigned int v);
extern int Rand_Next(void);
extern const short data_020bee8c[];

int func_0202224c(void *base, int op, int idx, int rhs) {
    int value = rhs;
    rhs = func_0202246c(base, 1, idx);
    switch (op) {
    case 0: value = (unsigned int)rhs + value; break;
    case 1: value = rhs - value; break;
    case 2: value = (unsigned int)rhs * value; break;
    case 3: value = rhs / value; break;
    case 4: value = rhs % value; break;
    case 5: value = (unsigned int)rhs & value; break;
    case 6: value = (unsigned int)rhs | value; break;
    case 7: value = (unsigned int)rhs ^ value; break;
    case 8: value = Rand_Next() % value; break;
    case 9: if (value < 0) value = -value; break;
    case 10: {
        int digits = 1;
        if (value < 0) value = -value;
        while (value >= 10) {
            value /= 10;
            digits++;
        }
        value = digits;
        break;
    }
    case 11: value = data_020bee8c[((unsigned short)(value << 8) >> 4) * 2 + 1] >> 4; break;
    case 12: value = data_020bee8c[((unsigned short)(value << 8) >> 4) * 2] >> 4; break;
    default: return 0;
    }
    if (idx >= 0x20) func_0202220c(base, idx - 0x20, value);
    else func_020221e0(idx, value);
    return 1;
}






