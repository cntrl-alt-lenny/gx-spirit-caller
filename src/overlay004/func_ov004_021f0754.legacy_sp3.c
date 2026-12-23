extern unsigned char data_ov004_02209620[];
extern unsigned char data_ov004_02293bc4;
extern unsigned char data_ov004_02293bcc;

extern int func_ov004_021f0b90(int value);
extern void func_ov004_021f085c(void);

void func_ov004_021f0754(int index)
{
    data_ov004_02293bc4 = index;
    data_ov004_02293bcc = func_ov004_021f0b90(data_ov004_02209620[index]);
    func_ov004_021f085c();
}
