#pragma thumb on
#include "ov004_aoss.h"
/* Makes the id of each request: the console's address and a random number. */
void func_ov004_021dd244(int count, AossId *ids, u8 *mac) {
    int i;
    for (i = 0; i < count; i++) {
        func_ov004_021dbe68(ids, mac, 6);
        ids->number = func_ov004_021dbc8c();
        ids->number = func_ov004_021dbd6c(ids->number);
        ids++;
    }
}
