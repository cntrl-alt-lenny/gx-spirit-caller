typedef unsigned char u8;

typedef struct {
    u8 unused00[0x40];
    int state;
    int mode;
} WirelessContext;

extern const char data_ov004_0220b2a8[];
extern const char data_ov004_0220b2cc[];
extern void (*data_ov004_02293c64)(unsigned int, const char *, ...);
extern WirelessContext *data_ov004_02293c68;
extern void func_ov004_021fbaa4(void);
extern int func_ov004_021fc444(void);
extern int func_ov004_021fc480(void);
extern int func_ov004_021fc5a8(void);
extern int func_ov004_021fc5e4(void);
extern void func_ov004_021fcc30(int);

void func_ov004_021fb954(void) {
    if (data_ov004_02293c68->state == 1) {
        if (data_ov004_02293c64 != 0) {
            data_ov004_02293c64(0x8000000, data_ov004_0220b2a8);
        }
        return;
    }
    if (data_ov004_02293c64 != 0) {
        data_ov004_02293c64(0x8000000, data_ov004_0220b2cc, data_ov004_02293c68->state);
    }
    if (data_ov004_02293c68->state != 6 && data_ov004_02293c68->state != 5 &&
        data_ov004_02293c68->state != 4) {
        func_ov004_021fcc30(3);
        func_ov004_021fbaa4();
        return;
    }

    func_ov004_021fcc30(3);
    switch (data_ov004_02293c68->mode) {
    case 3:
        if (func_ov004_021fc480() == 0) {
            func_ov004_021fbaa4();
        }
        break;
    case 1:
    case 5:
        if (func_ov004_021fc444() == 0) {
            func_ov004_021fbaa4();
        }
        break;
    case 2:
        if (func_ov004_021fc5e4() == 0) {
            func_ov004_021fbaa4();
        }
        break;
    case 0:
    case 4:
        if (func_ov004_021fc5a8() == 0) {
            func_ov004_021fbaa4();
        }
        break;
    }
}
