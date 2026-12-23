extern unsigned short data_ov004_02293ba0;

extern void func_ov004_021e7958(void (*callback)(void));
extern void func_ov004_021ec230(void);
extern void func_ov004_021ec274(void);
extern void func_ov004_021ec2d0(void);
extern void func_ov004_021ec2d4(void);
extern void func_ov004_021f8b84(void);

void func_ov004_021ebfec(void) {
    func_ov004_021ec2d4();
    func_ov004_021ec2d0();
    func_ov004_021ec274();
    data_ov004_02293ba0++;
    if (data_ov004_02293ba0 < 0x438) {
        return;
    }
    func_ov004_021f8b84();
    func_ov004_021e7958(func_ov004_021ec230);
}
