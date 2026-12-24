#pragma thumb on
#include "ov004_aoss.h"

/* Writes the items of the first request, the caller's name and the number 14,
 * and returns their size. */
s16 Ov004_WriteAossUserItems(u8 *out) {
    AossItem *item = (AossItem *)out;
    s16 size = 0;
    s16 length;
    s16 offset;
    u32 value;

    item->type = gOv004_AossSession.kind;
    item->kind = 1;
    length = gOv004_AossSession.nameLength;
    Ov004_AossMemcpy(item->value, gOv004_AossSession.name, length);
    item->length = Ov004_AossHtons(length);
    length += 6;
    offset = (length + 1) / 2 * 2;
    item->next = Ov004_AossHtons(offset);
    size += offset;
    item = (AossItem *)(out + offset);
    item->type = 0x60;
    item->kind = 0;
    item->next = Ov004_AossHtons(0);
    value = Ov004_AossHtonl(14);
    Ov004_AossMemcpy(item->value, &value, 4);
    item->length = Ov004_AossHtons(4);
    size += 10;
    return size;
}
