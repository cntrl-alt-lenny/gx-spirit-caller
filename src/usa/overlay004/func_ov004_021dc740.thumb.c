#pragma thumb on
#include "ov004_aoss.h"
/* Reads a block holding one text. */
int func_ov004_021dc740(AossBlock *block, u8 *out) {
    AossItem *item = (AossItem *)(block->data + 2);
    int length = func_ov004_021dbb08(item->length);
    if (length <= 0) return -1;
    if (item->type != 0x70) return -1;
    func_ov004_021dbc54(out, item->value, length);
    return 0;
}
