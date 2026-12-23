#include "ov004_wifi.h"

extern int func_02044e9c(ConsoleIdentity *rec);
extern void *func_02043a28(ConsoleIdentity *rec);

void func_ov004_021f7f44(void) {
    ConsoleIdentity rec;
    int i;
    int k;
    void *id;

    func_02094398(0, data_ov004_022939d0, 0x400);
    for (i = 0; i < 3; i++) {
        data_ov004_022939d0->pages[i].data.status = 0xff;
    }
    func_02044e9c(&rec);
    id = func_02043a28(&rec);
    for (i = 0; i < 2; i++) {
        func_02094688(id, data_ov004_022939d0->pages[i].owner, 0xe);
    }
    for (k = 0; k < 4; k++) {
        func_ov004_021f7dd4(k);
    }
}
