#pragma thumb on
#include "ov004_aoss.h"

/* Reads a block holding one text. */
int Ov004_ReadAossText(AossBlock *block, u8 *out) {
    AossItem *item = (AossItem *)(block->data + 2);
    int length = Ov004_AossNtohs(item->length);

    if (length <= 0) {
        return -1;
    }
    if (item->type != 0x70) {
        return -1;
    }
    Ov004_AossMemcpy(out, item->value, length);
    return 0;
}
