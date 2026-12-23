#include "ov004_wifi.h"

typedef void (*Proc)(void);

extern u8 data_ov004_022938d0;
extern int data_ov004_022938d4;
extern Proc data_ov004_022938dc;

extern void func_0209372c(void);

int func_ov004_021e7c1c(int a, int b, int c)
{
    int i;

    data_ov004_022938d4 = a;
    if (!func_ov004_021e7b98(b, c)) {
        return -1;
    }
    data_ov004_022938d0 = 0;
    func_ov004_021e7ac8();
    func_ov004_021e77ac();
    func_ov004_021f89dc();
    func_ov004_021e7744(func_ov004_021e8598);
    i = 0;
    do {
        func_ov004_021ffde4();
        data_ov004_022938dc();
        func_ov004_0220091c(i);
        func_ov004_021ff7f8();
        func_ov004_0220051c();
        func_0209372c();
    } while (!data_ov004_022938d0);
    func_ov004_021e7754();
    return 0;
}
