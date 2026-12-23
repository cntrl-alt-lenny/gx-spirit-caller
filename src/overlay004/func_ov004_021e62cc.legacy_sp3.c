typedef struct {
    char pad0[0x63];
    signed char cur;
    signed char prev;
} Work;

extern Work *data_ov004_02293b20;
extern signed char data_ov004_022093b0[][4];

extern void func_ov004_021e63a0(void);
extern void func_ov004_021f8be8(int a);

void func_ov004_021e62cc(int key)
{
    int old = data_ov004_02293b20->cur;

    data_ov004_02293b20->cur = data_ov004_022093b0[old][key];
    if (data_ov004_02293b20->cur == 0xd && (key == 1 || key == 3)) {
        data_ov004_02293b20->prev = old;
    } else if (data_ov004_02293b20->cur == -1) {
        if (data_ov004_02293b20->prev == 1 || data_ov004_02293b20->prev == 0xa) {
            data_ov004_02293b20->cur = 0xa;
        } else {
            data_ov004_02293b20->cur = 0xb;
        }
    } else if (data_ov004_02293b20->cur == -2) {
        if (data_ov004_02293b20->prev == 1 || data_ov004_02293b20->prev == 0xa) {
            data_ov004_02293b20->cur = 1;
        } else {
            data_ov004_02293b20->cur = 2;
        }
    }
    func_ov004_021e63a0();
    func_ov004_021f8be8(8);
}
