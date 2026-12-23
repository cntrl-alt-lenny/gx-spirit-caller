#pragma thumb on
#include "ov004_aoss.h"
/* Swaps the halves of the data. */
void func_ov004_021dbd58(u8 *data, int size, u8 *buffer) {
    int half = size / 2;
    func_ov004_021dbc54(buffer, data + half, half);
    func_ov004_021dbc54(buffer + half, data, half);
    func_ov004_021dbc54(data, buffer, size);
}
