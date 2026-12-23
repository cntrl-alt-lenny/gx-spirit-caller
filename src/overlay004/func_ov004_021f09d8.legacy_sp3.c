typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    u8 unk_00[0x38];
    void *snapTask;
} ScreenWork;

extern u16 data_ov004_02293bd0;
extern ScreenWork *data_ov004_02293bd4;

extern int func_0208bd88(int numer, int denom);
extern void func_ov004_021e3bb8(void);
extern void func_ov004_021f0790(void);
extern void func_ov004_021f0e64(void);
extern void func_ov004_021f1728(void);
extern void func_ov004_021f78b0(void);
extern void func_ov004_021f78c8(void);
extern void func_ov004_021f78e0(int a);
extern void func_ov004_02200aac(int a, void *task);

void func_ov004_021f09d8(void *task) {
    int rem;

    func_ov004_021f78b0();
    func_ov004_021e3bb8();
    data_ov004_02293bd0 += 6;
    rem = func_0208bd88(data_ov004_02293bd0, 29);
    if (rem >= 6) {
        func_ov004_021f0e64();
        return;
    }
    data_ov004_02293bd0 -= rem;
    func_ov004_021f1728();
    func_ov004_021f78e0(data_ov004_02293bd0 * 55 / 145);
    func_ov004_021f78c8();
    func_ov004_021f0790();
    data_ov004_02293bd4->snapTask = 0;
    func_ov004_02200aac(0, task);
}
