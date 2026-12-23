extern unsigned int func_0202b824(int id);
extern unsigned int func_0202b83c(int id);
extern unsigned int func_0202b854(int id);
extern unsigned int func_0202b86c(int id);
extern int func_0202bb88(int a);
extern int func_0202de48(int unused0);
extern int func_ov006_021b8c9c(int id, int slot);
extern unsigned short data_ov006_0224f2c0[];
extern short data_ov006_0224f2e0[][7];
extern short data_ov006_0224f2e2[][7];
extern short data_ov006_0224f2e4[][7];
extern short data_ov006_0224f2e6[][7];
extern short data_ov006_0224f2e8[][7];
extern short data_ov006_0224f2ea[][7];
extern short data_ov006_0224f2ec[][7];
extern int data_ov006_021cb204[];
extern int data_ov006_021cb220[];

int func_ov006_021b9900(int index, int id) {
    int value;
    int kind;
    if (data_ov006_0224f2c0[1] & 1) {
        value = func_0202bb88(id);
        if (value != data_ov006_0224f2e0[index][0]) return 0;
    }
    if (data_ov006_0224f2c0[1] & 2) {
        value = func_0202de48(id);
        switch (data_ov006_0224f2e2[index][0]) {
        case 0xf0:
            if (value != 0 && value != 1) return 0;
            break;
        case 0xf1:
            if (value != 7 && value != 8) return 0;
            break;
        default:
            if (value != data_ov006_0224f2e2[index][0]) return 0;
            break;
        }
    }
    if (data_ov006_0224f2c0[1] & 4) {
        value = func_0202b854(id);
        switch (data_ov006_0224f2e4[index][0]) {
        case 0:
            if (value < 1 || value > 4) return 0;
            break;
        case 1:
            if (value < 5 || value > 6) return 0;
            break;
        case 2:
            if (value < 7) return 0;
            break;
        }
    }
    if (data_ov006_0224f2c0[1] & 8) {
        value = func_0202b83c(id);
        if (value != data_ov006_0224f2e6[index][0]) return 0;
    }
    if (data_ov006_0224f2c0[1] & 0x10) {
        value = func_0202b824(id);
        if (value != data_ov006_0224f2e8[index][0]) return 0;
    }
    if (data_ov006_0224f2c0[1] & 0x20) {
        kind = func_0202de48(id);
        value = func_0202b86c(id);
        if (kind == 7) {
            if (data_ov006_021cb204[value] != data_ov006_0224f2ea[index][0]) return 0;
        } else if (kind == 8) {
            if (data_ov006_021cb220[value] != data_ov006_0224f2ea[index][0]) return 0;
        } else return 0;
    }
    if (data_ov006_0224f2c0[1] & 0x40) {
        if (func_ov006_021b8c9c(id, data_ov006_0224f2ec[index][0]) == 0) return 0;
    }
    return 1;
}
