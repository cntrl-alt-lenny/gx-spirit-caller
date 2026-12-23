#include "../game/ov004_core.h"
#include <runtime/string.h>

typedef struct { char pad[0xbcc]; signed char value; } Input;
extern Input data_02103fcc;
extern char data_02104b9a[];
extern int func_ov004_021cc000(int value);
extern void func_02020cac(void *src, int flag);
extern int func_020371b8(int a0, int r1, int r2, int r3);

void func_ov004_021cc13c(void) {
    char request[32];
    func_ov004_021cc000(1);
    *(int *)request = 3;
    request[8] = data_02103fcc.value;
    strcpy(request + 9, data_02104b9a);
    func_02020cac(request, 0);
    data_ov004_0220b2a0.nextScreen = 1;
    ++data_ov004_0220b2a0.step;
    data_ov004_0220b2a0.recordsChanged = 1;
    func_020371b8(0x3a, -1, 0, 1);
}
