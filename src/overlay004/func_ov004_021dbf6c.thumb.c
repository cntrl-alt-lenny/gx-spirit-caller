#pragma thumb on
#include "ov004_aoss.h"
/* Swaps the halves of the data. */
void func_ov004_021dbf6c(u8 *data, int size, u8 *buffer) {
    int half = size / 2;
    func_ov004_021dbe68(buffer, data + half, half);
    func_ov004_021dbe68(buffer + half, data, half);
    func_ov004_021dbe68(data, buffer, size);
}
