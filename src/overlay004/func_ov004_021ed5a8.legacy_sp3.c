typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    void *networks;
    u8 unused04[0x34];
    void *busy;
    void *task;
    u16 maxScroll;
    u8 unused42[0xe];
    signed char pressed;
    u8 visibleCount;
    u8 selected;
    u8 count;
    u8 confirmed;
    u8 delay;
    u8 unused56;
    u8 disabled;
    u8 scrollErrorPlayed;
} NetworkList;

extern u16 data_ov004_02293bb0;
extern NetworkList *data_ov004_02293bb4;
extern int func_0208bd88(int numer, int denom);
extern int func_0208bde0(int numer, int denom);
extern void func_ov004_021e3620(void);
extern void func_ov004_021e3638(void);
extern void func_ov004_021e3bb8(void);
extern void func_ov004_021ecbe4(void);
extern void func_ov004_021eccb0(void *);
extern void func_ov004_021ecd50(void *);
extern void func_ov004_021ed0f0(void);
extern u8 func_ov004_021f78ec(void);
extern u8 func_ov004_021f7900(void);
extern void func_ov004_021f8be8(int);
extern void *func_ov004_02200b60(int, void (*)(void *), void *, unsigned int);

void func_ov004_021ed5a8(void) {
    int remainder;

    if (data_ov004_02293bb4->busy != 0) {
        return;
    }
    if (data_ov004_02293bb4->delay != 0) {
        data_ov004_02293bb4->delay--;
    }

    switch (func_ov004_021f78ec()) {
    case 1:
        data_ov004_02293bb4->disabled = 1;
        func_ov004_021e3620();
        break;
    case 2:
        if (data_ov004_02293bb4->delay == 0) {
            func_ov004_021e3bb8();
            data_ov004_02293bb0 = func_0208bde0(func_ov004_021f7900() * data_ov004_02293bb4->maxScroll,
                                               data_ov004_02293bb4->count);
            func_ov004_021ed0f0();
            data_ov004_02293bb4->delay = 4;
        }
        break;
    case 3:
        data_ov004_02293bb4->disabled = 0;
        func_ov004_021e3638();
        data_ov004_02293bb0 = func_0208bde0(func_ov004_021f7900() * data_ov004_02293bb4->maxScroll,
                                           data_ov004_02293bb4->count);
        func_ov004_021f8be8(0x13);
        func_ov004_021ed0f0();
        remainder = func_0208bd88(data_ov004_02293bb0, 0x1c);
        if (remainder == 0) {
            func_ov004_021ecbe4();
        } else if (remainder < 0xe) {
            data_ov004_02293bb4->busy = func_ov004_02200b60(0, func_ov004_021ecd50, 0, 0x78);
        } else {
            data_ov004_02293bb4->busy = func_ov004_02200b60(0, func_ov004_021eccb0, 0, 0x78);
        }
        break;
    case 4:
        if (data_ov004_02293bb0 == 0) {
            if (data_ov004_02293bb4->scrollErrorPlayed == 0) {
                func_ov004_021f8be8(9);
                data_ov004_02293bb4->scrollErrorPlayed = 1;
            }
        } else {
            func_ov004_021f8be8(0x13);
            data_ov004_02293bb4->busy = func_ov004_02200b60(0, func_ov004_021ecd50, 0, 0x78);
        }
        break;
    case 6:
        if (data_ov004_02293bb4->visibleCount <= 4U || data_ov004_02293bb0 == data_ov004_02293bb4->maxScroll) {
            if (data_ov004_02293bb4->scrollErrorPlayed == 0) {
                func_ov004_021f8be8(9);
                data_ov004_02293bb4->scrollErrorPlayed = 1;
            }
        } else {
            func_ov004_021f8be8(0x13);
            data_ov004_02293bb4->busy = func_ov004_02200b60(0, func_ov004_021eccb0, 0, 0x78);
        }
        break;
    case 5:
    case 7:
        data_ov004_02293bb4->scrollErrorPlayed = 0;
        break;
    }
}
