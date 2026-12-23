extern int data_ov002_022d008c[];
extern short data_ov002_022ca48c[];
extern short data_ov002_022ca48e[];
extern int func_ov002_022b0348(int);

int func_ov002_022b12b0(int arg)
{
    int value;
    int factor;
    switch (data_ov002_022d008c[0x340]) {
    case 1:
        if (data_ov002_022d008c[0x341] == 3 && arg > 0)
            return 0;
        break;
    case 2:
    case 3:
        if (arg > 5)
            return 0;
        break;
    }
    value = func_ov002_022b0348(arg);
    if (value >= data_ov002_022ca48c[arg * 2]) {
        factor = data_ov002_022ca48e[arg * 2];
        factor = factor > 0 ? value * factor : value / -factor;
        return factor;
    }
    return 0;
}


