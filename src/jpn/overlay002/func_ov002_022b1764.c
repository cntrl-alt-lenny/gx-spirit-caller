extern int data_02103fcc[];
extern int data_ov002_022d008c[];
extern unsigned int data_02104e6c[];
extern unsigned short data_0210586c[];
extern int data_ov002_022d0e4c[];
extern unsigned int func_0201174c(int i);
extern int func_02034734(void);
extern int func_ov002_022b02b8(int v);
extern int func_ov002_022b12b0(int arg);

typedef struct { int pad0[2]; unsigned int count; int pad1[6]; int n; int pad2[12]; int amount; int pad3[14]; unsigned short cards[1]; } State;
int func_ov002_022b1764(State *p, int kind)
{
    int value;
    int sum;
    int i;
    switch (kind) {
    case 1:
        if (data_02103fcc[0x2eb] >= 0 && func_02034734() != 0)
            return 0;
        if (data_ov002_022d008c[0x340] == 1 && data_ov002_022d008c[0x341] != 3) {
            value = func_0201174c(data_02103fcc[0x2e9]);
            if (((data_02104e6c[0x299] & 0x1f00000) >> 20) == 4)
                return value * (data_0210586c[0x4c] * 4 + 102) / 100;
            return value;
        }
        return 0;
    case 11:
        if (data_ov002_022d008c[0x340] == 1 && data_ov002_022d008c[0x341] != 3)
            return func_0201174c(data_02103fcc[0x2e9]);
        return 0;
    case 2:
        if (data_02103fcc[0x2eb] >= 0 && func_02034734() != 0)
            return 0;
        if (data_ov002_022d0e4c[0x33] == 0)
            return 0;
        if (data_ov002_022d008c[0x340] == 1 && data_ov002_022d008c[0x341] != 3) {
            value = func_0201174c(data_02103fcc[0x2e9]);
            return value / 10;
        }
        return 0;
    case 3:
        return 0;
    case 4:
        if (data_ov002_022d008c[0x341] != 3)
            return 0;
        return data_02103fcc[0x2e9] * 150;
    case 6:
        if (data_ov002_022d008c[0x340] != 3)
            return 0;
        value = func_0201174c(data_02103fcc[0x2e9]);
        return value / 2;
    case 10: {
        unsigned int j;
        int total;
        total = 0;
        for (j = 0; j < p->count; j++) {
            if (func_02034734() == 2 && data_02103fcc[0x2eb] < 0)
                value = data_0210586c[0x2c];
            else
                value = data_0210586c[0x29];
            total += value - j;
        }
        return total * 100;
    }
    case 116:
        sum = 0;
        for (i = 0; i < p->n; i++) {
            if (func_ov002_022b02b8(p->cards[i] - 4))
                sum++;
        }
        return sum * 50;
    case 117:
        if (((data_02104e6c[0x299] & 0x1f00000) >> 20) != 1)
            return p->amount;
        return p->amount * (data_0210586c[0x40] * 4 + 102) / 100;
    default:
        return func_ov002_022b12b0(kind - 4);
    }
}


