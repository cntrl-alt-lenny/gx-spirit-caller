extern unsigned char data_ov004_02293b98;
extern void func_ov004_021e8370(void (*callback)(void));
extern void func_ov004_021ebea4(void);
extern void func_ov004_021e3a0c(int value);
extern void func_ov004_021e3030(int value);
/* no parameter list: the definition takes a pointer, but 0xb is passed here */
extern int func_ov004_021f8be8();
extern void func_ov004_021e7958(void (*callback)(void));
extern void func_ov004_021ebb10(void);
extern void func_ov004_021ebe68(void);

void func_ov004_021ebf40(void) {
    func_ov004_021e8370(func_ov004_021ebb10);
    data_ov004_02293b98 = 0;
    func_ov004_021ebea4();
    func_ov004_021e3a0c(0x1c);
    func_ov004_021e3030(0);
    func_ov004_021f8be8(0xb);
    func_ov004_021e7958(func_ov004_021ebe68);
}
