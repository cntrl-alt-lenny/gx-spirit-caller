typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    u8 unk_00[0xf5];
    u8 unkF5;
    u8 unkF6;
} MenuWork;

extern u8 data_ov004_02209608[];
extern u8 data_ov004_02293bc4;
extern u8 data_ov004_02293bcc;
extern u16 data_ov004_02293bd0;

extern int func_0208bde0(int numer, int denom);
extern void func_ov004_021f085c(void);
extern MenuWork *func_ov004_021f8b00(void);

void func_ov004_021f0790(void) {
    MenuWork *work;
    int index;

    if ((u8)(data_ov004_02293bc4 + 0xf5) <= 2) {
        func_ov004_021f085c();
        return;
    }
    work = func_ov004_021f8b00();
    index = data_ov004_02293bcc + func_0208bde0(data_ov004_02293bd0, 29);
    switch (index) {
    case 2:
        if (work->unkF5) {
            data_ov004_02293bc4 = 2;
        } else {
            data_ov004_02293bc4 = 3;
        }
        break;
    case 6:
        if (work->unkF6) {
            data_ov004_02293bc4 = 7;
        } else {
            data_ov004_02293bc4 = 8;
        }
        break;
    default:
        data_ov004_02293bc4 = data_ov004_02209608[index];
        break;
    }
    func_ov004_021f085c();
}
