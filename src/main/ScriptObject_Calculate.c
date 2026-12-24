extern int ScriptObject_ReadOperand(void *base, int mode, int val);
extern int func_02022260(void *p, int idx, unsigned int v);
extern int Script_SetSharedValue(unsigned int idx, unsigned int v);
extern int Rand_Next(void);
extern const short gSinCosTable[];

int ScriptObject_Calculate(void *base, int op, int idx, int rhs) {
    int value = rhs;
    rhs = ScriptObject_ReadOperand(base, 1, idx);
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
    case 11: value = gSinCosTable[((unsigned short)(value << 8) >> 4) * 2 + 1] >> 4; break;
    case 12: value = gSinCosTable[((unsigned short)(value << 8) >> 4) * 2] >> 4; break;
    default: return 0;
    }
    if (idx >= 0x20) func_02022260(base, idx - 0x20, value);
    else Script_SetSharedValue(idx, value);
    return 1;
}






