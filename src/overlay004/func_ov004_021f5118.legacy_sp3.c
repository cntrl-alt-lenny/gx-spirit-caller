typedef struct {
    unsigned char v[4];
} Table4;

extern Table4 data_ov004_022097a4;
extern signed char data_ov004_02293bfc;
extern int data_ov004_02293c04;
extern void func_ov004_021f7178(int base, int src, int dst);

void func_ov004_021f5118(void) {
    Table4 t = data_ov004_022097a4;
    int slot = t.v[data_ov004_02293bfc];

    func_ov004_021f7178(data_ov004_02293c04, slot, slot);
}
