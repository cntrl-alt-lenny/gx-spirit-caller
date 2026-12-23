typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    u8 unused00[0x38];
    void *busy;
} NetworkList;

extern u16 data_ov004_02293bd0;
extern NetworkList *data_ov004_02293bd4;
extern int func_0208bd88(int numer, int denom);
extern void func_ov004_021e3bb8(void);
extern void func_ov004_021f0790(void);
extern void func_ov004_021f0e64(void);
extern void func_ov004_021f1728(void);
extern void func_ov004_021f78b0(void);
extern void func_ov004_021f78c8(void);
extern void func_ov004_021f78e0(int);
extern void func_ov004_02200aac(int, void *);

void func_ov004_021f0a84(void *task) {
    int rem;

    func_ov004_021f78b0();
    func_ov004_021e3bb8();
    if (data_ov004_02293bd0 > 6) {
        data_ov004_02293bd0 -= 6;
    } else {
        data_ov004_02293bd0 = 0;
    }
    rem = func_0208bd88(data_ov004_02293bd0, 0x1d);
    if (rem == 0x17) {
        func_ov004_021f1728();
        return;
    }
    if (rem > 0x17) {
        data_ov004_02293bd0 += 0x1d - rem;
        rem = 0;
    }
    func_ov004_021f0e64();
    if (rem != 0) {
        return;
    }
    func_ov004_021f78e0(data_ov004_02293bd0 * 0x37 / 0x91);
    func_ov004_021f78c8();
    func_ov004_021f0790();
    data_ov004_02293bd4->busy = 0;
    func_ov004_02200aac(0, task);
}
