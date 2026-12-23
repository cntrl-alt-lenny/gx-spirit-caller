#pragma thumb on
#include "ov004_aoss.h"
/* Checks who an answer comes from: 0 when it is the access point already
 * answering, or the first answer to the first request; 1 for a stranger; 2 for
 * an answer that comes too early. */
int func_ov004_021dcb08(int command, AossId *id) {
    int result = 0;
    int i;
    int known = 0;
    for (i = 0; i < 6; i++) {
        if (data_ov004_022913bc.mac[i] != 0) {
            known = 1;
            break;
        }
    }
    if (known) {
        if (func_ov004_021dbc64(&data_ov004_022913bc, id, 6))
            result = 1;
    } else {
        if (command != 0x1000)
            result = 2;
    }
    return result;
}
