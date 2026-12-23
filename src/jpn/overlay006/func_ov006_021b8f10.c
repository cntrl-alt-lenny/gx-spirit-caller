extern unsigned short func_0202b060(int id);
extern unsigned short func_0202b2e8(int id);
extern int func_0202de48(int unused0);
extern int func_0202b8fc(int unused0);
extern int func_0202b92c(int unused0);
extern unsigned int func_0202b83c(int id);
extern unsigned int func_0202b824(int id);
extern unsigned int func_0202b854(int id);
extern unsigned int func_0202b86c(int id);
extern int func_0202bb24(int a);
extern unsigned short data_ov006_0224f2c0[];
extern int data_ov006_021cb23c[];
extern int data_ov006_021cb264[];
extern int data_ov006_021cb1cc[];
extern int data_ov006_021cb1e8[];
extern unsigned char data_ov006_0225bdc0[];

int func_ov006_021b8f10(unsigned short *a, unsigned short *b) {
    int id1 = *a;
    int id2 = *b;
    int x, y, k1, k2;
    if (data_ov006_0224f2c0[0] & 1) {
        x = func_0202b2e8(id1); y = func_0202b2e8(id2);
        if (x != y) return x-y;
    }
    if (data_ov006_0224f2c0[0] & 2) {
        x = func_0202de48(id1); y = func_0202de48(id2);
        if (x != y) return x-y;
    }
    if (data_ov006_0224f2c0[0] & 4) {
        x = func_0202de48(id1); y = func_0202de48(id2);
        if (x == 7) k1 = 0xfe; else if (x == 8) k1 = 0xff; else k1 = 0;
        if (y == 7) k2 = 0xfe; else if (y == 8) k2 = 0xff; else k2 = 0;
        if (k1 != k2) return k1-k2;
        if (k1 == 0) {
            x = (short)func_0202b8fc(id1); y = (short)func_0202b8fc(id2);
            if (x != y) return y-x;
        }
    }
    if (data_ov006_0224f2c0[0] & 8) {
        x = func_0202de48(id1); y = func_0202de48(id2);
        if (x == 7) k1 = 0xfe; else if (x == 8) k1 = 0xff; else k1 = 0;
        if (y == 7) k2 = 0xfe; else if (y == 8) k2 = 0xff; else k2 = 0;
        if (k1 != k2) return k1-k2;
        if (k1 == 0) {
            x = (short)func_0202b92c(id1); y = (short)func_0202b92c(id2);
            if (x != y) return y-x;
        }
    }
    if (data_ov006_0224f2c0[0] & 0x10) {
        x = func_0202b83c(id1); y = func_0202b83c(id2);
        x = data_ov006_021cb23c[x]; y = data_ov006_021cb23c[y];
        if (x != y) return x-y;
    }
    if (data_ov006_0224f2c0[0] & 0x20) {
        x = func_0202b824(id1); y = func_0202b824(id2);
        x = data_ov006_021cb264[x]; y = data_ov006_021cb264[y];
        if (x != y) return x-y;
    }
    if (data_ov006_0224f2c0[0] & 0x40) {
        x = func_0202b854(id1); y = func_0202b854(id2);
        if (x != y) return y-x;
    }
    if (data_ov006_0224f2c0[0] & 0x80) {
        x = func_0202de48(id1); y = func_0202de48(id2);
        if (x == 7) k1 = -2; else if (x == 8) k1 = -1; else k1 = x;
        if (y == 7) k2 = -2; else if (y == 8) k2 = -1; else k2 = y;
        if (k1 != k2) return k1-k2;
        if (x == 7) {
            x = func_0202b86c(id1); y = func_0202b86c(id2);
            x = data_ov006_021cb1cc[x]; y = data_ov006_021cb1cc[y];
            if (x != y) return x-y;
        } else if (x == 8) {
            x = func_0202b86c(id1); y = func_0202b86c(id2);
            x = data_ov006_021cb1e8[x]; y = data_ov006_021cb1e8[y];
            if (x != y) return x-y;
        }
    }
    if (data_ov006_0224f2c0[0] & 0x100) {
        x = data_ov006_0225bdc0[func_0202b060(id1)]; y = data_ov006_0225bdc0[func_0202b060(id2)];
        if (x != y) return x-y;
    }
    if (data_ov006_0224f2c0[0] & 0x200) {
        x = func_0202bb24(id1) != 0; y = func_0202bb24(id2) != 0;
        if (x != y) return y-x;
    }
    if (data_ov006_0224f2c0[0] & 0x4000) {
        x = func_0202de48(id1); y = func_0202de48(id2);
        if (x != y) return x-y;
    }
    if (data_ov006_0224f2c0[0] & 0x8000) {
        x = func_0202b2e8(id1); y = func_0202b2e8(id2);
        if (x != y) return x-y;
    }
    return id1-id2;
}
