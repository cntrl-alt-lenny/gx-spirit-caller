#pragma thumb on
#include "ov004_aoss.h"
/* Writes the items of the first request, the caller's name and the number 14,
 * and returns their size. */
s16 func_ov004_021dc474(u8 *out) {
    AossItem *item = (AossItem *)out;
    s16 size = 0;
    s16 length;
    s16 offset;
    u32 value;

    item->type = data_ov004_02291630.kind;
    item->kind = 1;
    length = data_ov004_02291630.nameLength;
    func_ov004_021dbe68(item->value, data_ov004_02291630.name, length);
    item->length = func_ov004_021dbd6c(length);
    length += 6;
    offset = (length + 1) / 2 * 2;
    item->next = func_ov004_021dbd6c(offset);
    size += offset;
    item = (AossItem *)(out + offset);
    item->type = 0x60;
    item->kind = 0;
    item->next = func_ov004_021dbd6c(0);
    value = func_ov004_021dbd84(14);
    func_ov004_021dbe68(item->value, &value, 4);
    item->length = func_ov004_021dbd6c(4);
    size += 10;
    return size;
}
