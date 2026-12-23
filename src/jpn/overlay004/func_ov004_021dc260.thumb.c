#pragma thumb on
#include "ov004_aoss.h"
/* Writes the items of the first request, the caller's name and the number 14,
 * and returns their size. */
s16 func_ov004_021dc260(u8 *out) {
    AossItem *item = (AossItem *)out;
    s16 size = 0;
    s16 length;
    s16 offset;
    u32 value;

    item->type = data_ov004_022913d0.kind;
    item->kind = 1;
    length = data_ov004_022913d0.nameLength;
    func_ov004_021dbc54(item->value, data_ov004_022913d0.name, length);
    item->length = func_ov004_021dbb58(length);
    length += 6;
    offset = (length + 1) / 2 * 2;
    item->next = func_ov004_021dbb58(offset);
    size += offset;
    item = (AossItem *)(out + offset);
    item->type = 0x60;
    item->kind = 0;
    item->next = func_ov004_021dbb58(0);
    value = func_ov004_021dbb70(14);
    func_ov004_021dbc54(item->value, &value, 4);
    item->length = func_ov004_021dbb58(4);
    size += 10;
    return size;
}
