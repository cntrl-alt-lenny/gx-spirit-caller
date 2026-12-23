typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    u8 unused00[0x38];
    void *busy;
    u8 unused3c[4];
    u16 divisor;
    u8 unused42[0x11];
    u8 factor;
} NetworkList;

extern u16 data_ov004_02293bb0;
extern NetworkList *data_ov004_02293bb4;
extern int func_0208bd88(int, int);
extern int func_0208bde0(int, int);
extern void func_ov004_021e3bb8(void);
extern void func_ov004_021ecbe4(void);
extern void func_ov004_021ece2c(void);
extern void func_ov004_021ed0f0(void);
extern void func_ov004_021f78b0(void);
extern void func_ov004_021f78c8(void);
extern void func_ov004_021f78e0(int);
extern void func_ov004_02200aac(int, void *);

void func_ov004_021ecd50(void *task) {
    int rem;

    func_ov004_021f78b0();
    func_ov004_021e3bb8();
    if (data_ov004_02293bb0 > 4) {
        data_ov004_02293bb0 -= 4;
    } else {
        data_ov004_02293bb0 = 0;
    }
    rem = func_0208bd88(data_ov004_02293bb0, 0x1c);
    if (rem == 0x18) {
        func_ov004_021ed0f0();
        return;
    }
    if (rem > 0x18) {
        data_ov004_02293bb0 += 0x1c - rem;
        rem = 0;
    }
    func_ov004_021ece2c();
    if (rem != 0) {
        return;
    }
    func_ov004_021f78e0(func_0208bde0(data_ov004_02293bb0 * data_ov004_02293bb4->factor,
                                      data_ov004_02293bb4->divisor));
    func_ov004_021f78c8();
    func_ov004_021ecbe4();
    data_ov004_02293bb4->busy = 0;
    func_ov004_02200aac(0, task);
}
