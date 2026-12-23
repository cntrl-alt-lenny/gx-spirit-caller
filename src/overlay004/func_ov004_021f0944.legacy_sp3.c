typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned long u32;

typedef struct {
    u8 unk_00[0x44];
    u8 scrolled;
} ScreenWork;

extern u16 data_ov004_02293bd0;
extern ScreenWork *data_ov004_02293bd4;
extern u8 data_ov004_02209614[];

extern int func_0208bd88(int numer, int denom);
extern int func_0208bde0(int numer, int denom);

static inline void SetBg0Offset(int x, int y) {
    *(volatile u32 *)0x04000010 = (x & 0x1ff) | ((y << 16) & 0x01ff0000);
}

static inline void SetBg2Offset(int x, int y) {
    *(volatile u32 *)0x04000018 = (x & 0x1ff) | ((y << 16) & 0x01ff0000);
}

void func_ov004_021f0944(void) {
    int line;
    int y;

    if (data_ov004_02293bd4->scrolled == 0) {
        return;
    }
    line = func_0208bde0(data_ov004_02293bd0, 29);
    y = func_0208bd88(data_ov004_02293bd0, 29) - 0x33;
    SetBg0Offset(0, y);
    SetBg2Offset(0, y + data_ov004_02209614[line]);
    data_ov004_02293bd4->scrolled = 0;
}
