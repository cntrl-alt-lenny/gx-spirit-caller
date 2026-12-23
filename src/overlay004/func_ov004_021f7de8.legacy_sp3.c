#include "ov004_wifi.h"

extern int func_0209eb48(void (*callback)(ScanCallback *), ScanParam *msg);
extern void func_ov004_021f7c54(ScanCallback *arg);

int func_ov004_021f7de8(void) {
    return func_0209eb48(func_ov004_021f7c54, &data_ov004_02293c2c->scan) == 2;
}
