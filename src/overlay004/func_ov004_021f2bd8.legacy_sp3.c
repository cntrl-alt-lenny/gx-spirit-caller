/* func_ov004_021f2bd8: react to the connection state: either schedule the
 * next screen, or show the error message and schedule its handler. */

typedef unsigned char u8;

extern u8 data_ov004_02293bd8;

extern void func_ov004_021e3620(void);
extern void func_ov004_021e7958(void (*func)(void));
extern int func_ov004_021e84c0(void);
extern void func_ov004_021f2ba0(void);
extern void func_ov004_021f2dcc(void);
extern void func_ov004_021f8b84(void);
extern void func_ov004_021f8be8(int id);
extern void func_ov004_021fa898(int message, int a, int b, int c, int d);

void func_ov004_021f2bd8(void) {
    switch (func_ov004_021e84c0()) {
    case 2:
        data_ov004_02293bd8 = 1;
        func_ov004_021e7958(func_ov004_021f2dcc);
        break;
    case 4:
        data_ov004_02293bd8 = 0;
        func_ov004_021f8b84();
        func_ov004_021f8be8(9);
        func_ov004_021fa898(0xd, 1, 1, -1, 0);
        func_ov004_021e3620();
        func_ov004_021e7958(func_ov004_021f2ba0);
        break;
    }
}
