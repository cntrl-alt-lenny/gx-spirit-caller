typedef unsigned char u8;
typedef unsigned short u16;

extern u16 data_ov004_02209408[][4];
extern u16 data_ov004_0220940a[][4];
extern u16 data_ov004_0220940c[][4];
extern u16 data_ov004_0220940e[][4];
extern u8 data_ov004_02293b60;

extern void func_ov004_021e8e5c(void);
extern void func_ov004_021e3e68(int a);
extern void func_ov004_021e3834(int a, int b, int c);
extern void func_ov004_021f8d20(int a);
extern void func_ov004_021e3bf8(int a, int b, int c, int d);
extern void func_ov004_021e7958(void (*fn)(void));
extern void func_ov004_021e8e00(void);

void func_ov004_021e8f50(void) {
    func_ov004_021e8e5c();
    func_ov004_021e3e68(0);
    func_ov004_021e3834(0x2e, -1, 0);
    func_ov004_021f8d20(4);
    func_ov004_021e3bf8(data_ov004_02209408[data_ov004_02293b60][0],
                        data_ov004_0220940c[data_ov004_02293b60][0],
                        data_ov004_0220940a[data_ov004_02293b60][0],
                        data_ov004_0220940e[data_ov004_02293b60][0]);
    func_ov004_021e7958(func_ov004_021e8e00);
}
