typedef unsigned char u8;
typedef unsigned short u16;

struct Entry {
    u16 value;
    u16 pad[3];
};

extern struct Entry data_ov004_02209408[];
extern struct Entry data_ov004_0220940a[];
extern struct Entry data_ov004_0220940c[];
extern struct Entry data_ov004_0220940e[];
extern u8 data_ov004_02293b60;

extern void func_ov004_021e3bf8(int a, int b, int c, int d);
extern void func_ov004_021f8be8(int a);

void func_ov004_021e89e8(int mode) {
    if (mode == 1) {
        return;
    }
    if (mode == 3) {
        return;
    }
    data_ov004_02293b60 ^= 1;
    func_ov004_021f8be8(8);
    func_ov004_021e3bf8(data_ov004_02209408[data_ov004_02293b60].value,
                        data_ov004_0220940c[data_ov004_02293b60].value,
                        data_ov004_0220940a[data_ov004_02293b60].value,
                        data_ov004_0220940e[data_ov004_02293b60].value);
}
