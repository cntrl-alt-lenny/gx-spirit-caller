extern unsigned char data_ov004_02293b6c;
extern int data_ov004_02293b74;
extern unsigned char data_ov004_02209440[];
extern void func_ov004_021f7178(int base, int src, int dst);

void func_ov004_021e9c44(void) {
    int slot = data_ov004_02209440[data_ov004_02293b6c];

    func_ov004_021f7178(data_ov004_02293b74, slot, slot);
}
