typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    u8 info[0x28];
    u8 status;
    u8 flags;
} Network;

typedef struct {
    Network *networks;
    u8 unused04[0x34];
    int busy;
    u8 unused3c[0x16];
    u8 selected;
    u8 count;
    u8 confirmed;
    u8 delay;
    u8 unused56;
    u8 disabled;
} NetworkList;

extern u8 data_ov004_02293bac;
extern u16 data_ov004_02293bb0;
extern NetworkList *data_ov004_02293bb4;
extern int func_0208bde0(int numer, int denom);
extern void func_ov004_021e3620(void);
extern signed char func_ov004_021e36b0(void);
extern void func_ov004_021e7958(void (*)(void));
extern void func_ov004_021ec8e4(void);
extern void func_ov004_021ec91c(void);
extern void func_ov004_021ed444(void);
extern void func_ov004_021f78b0(void);
extern void func_ov004_021f8be8(int);
extern void func_ov004_021fa898(int, int, int, int, int);

void func_ov004_021ed46c(void) {
    int index;

    if (data_ov004_02293bb4->busy != 0) {
        return;
    }
    if (data_ov004_02293bb4->disabled != 0) {
        return;
    }
    switch (func_ov004_021e36b0()) {
    case 0:
        func_ov004_021f8be8(7);
        break;
    case 1:
        if (data_ov004_02293bac == 4) {
            data_ov004_02293bb4->confirmed = 1;
            func_ov004_021f8be8(6);
            func_ov004_021ec91c();
        } else {
            index = data_ov004_02293bac + func_0208bde0(data_ov004_02293bb0, 0x1c);
            if (data_ov004_02293bb4->networks[index].status == 2) {
                func_ov004_021f8be8(9);
                func_ov004_021f78b0();
                func_ov004_021e3620();
                func_ov004_021fa898(14, 1, 1, -1, 0);
                func_ov004_021e7958(func_ov004_021ec8e4);
                return;
            }
            data_ov004_02293bb4->confirmed = 1;
            data_ov004_02293bb4->selected = index;
            func_ov004_021f8be8(6);
        }
        break;
    default:
        return;
    }
    func_ov004_021e7958(func_ov004_021ed444);
}
