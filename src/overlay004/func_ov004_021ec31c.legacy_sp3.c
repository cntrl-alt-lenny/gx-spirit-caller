typedef unsigned char u8;

extern u8 data_ov004_02293b9c;
extern void *data_ov004_02293ba4;
extern void func_ov004_021e3620(void);
extern int func_ov004_021e76a8(void);
extern void func_ov004_021e7958(void (*)(void));
extern void func_ov004_021ebfec(void);
extern void func_ov004_021ec070(void);
extern void func_ov004_021ec274(void);
extern void func_ov004_021ec2d0(void);
extern void func_ov004_021ec2d4(void);
extern void func_ov004_021f8b84(void);
extern void func_ov004_021f8be8(int);
extern void func_ov004_021fa898(int, int, int, int, int);
extern void func_ov004_02200aa0(int, void *);

void func_ov004_021ec31c(void) {
    func_ov004_021ec2d4();
    func_ov004_021ec2d0();
    func_ov004_021ec274();
    switch (func_ov004_021e76a8()) {
    case 0:
        return;
    case 1:
        if (data_ov004_02293ba4 == 0) {
            return;
        }
        data_ov004_02293b9c = 1;
        func_ov004_02200aa0(1, data_ov004_02293ba4);
        data_ov004_02293ba4 = 0;
        func_ov004_021e7958(func_ov004_021ebfec);
        break;
    case 2:
        if (data_ov004_02293ba4 == 0) {
            return;
        }
        func_ov004_021f8b84();
        func_ov004_021fa898(0xc, 1, 1, -1, 0);
        func_ov004_021f8be8(9);
        func_ov004_021e3620();
        func_ov004_02200aa0(1, data_ov004_02293ba4);
        data_ov004_02293ba4 = 0;
        func_ov004_021e7958(func_ov004_021ec070);
        break;
    }
}
