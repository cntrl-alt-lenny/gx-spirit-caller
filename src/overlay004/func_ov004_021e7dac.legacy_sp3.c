typedef struct {
    unsigned int kind : 4;
    unsigned int flag : 1;
    unsigned int rest : 27;
} Mode;

extern signed char data_ov004_02293b2c;
extern Mode data_ov004_02293b38;

int func_ov004_021e7dac(int index, unsigned int value) {
    data_ov004_02293b2c = index;
    *(unsigned int *)&data_ov004_02293b38 = value;
    if (index < 0 || index > 5) {
        return 0;
    }
    if (data_ov004_02293b38.kind > 1) {
        return 0;
    }
    if (index != 0 && ((value >> 4) & 1)) {
        return 0;
    }
    if (index == 0 && !((*(unsigned int *)&data_ov004_02293b38 >> 4) & 1)) {
        return 0;
    }
    return 1;
}
