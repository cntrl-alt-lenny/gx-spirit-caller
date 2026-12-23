struct State {
    char pad_00[0x62];
    signed char cur;
};

extern struct State *data_ov004_02293b20;
extern void func_ov004_021e642c(int index, int on);

void func_ov004_021e695c(int index) {
    if (index == data_ov004_02293b20->cur) {
        return;
    }
    func_ov004_021e642c(index, 1);
    func_ov004_021e642c(data_ov004_02293b20->cur, 0);
    data_ov004_02293b20->cur = index;
}
