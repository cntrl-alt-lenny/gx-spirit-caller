#pragma thumb on
#include "ov004_aoss.h"
/* Reads the items of a WPA network. */
int func_ov004_021dc998(AossBlock *block, AossWpaNetwork *out) {
    AossItem *item = (AossItem *)(block->data + 2);
    u32 length;
    for (;;) {
        length = func_ov004_021dbd1c(item->length);
        switch (item->type) {
        case 0x30:
        case 0x40:
            if (length > 0x40) return -1;
            break;
        case 0x35:
        case 0x45:
            if (length > 0x21) return -1;
            break;
        }
        switch (item->type) {
        case 0x30:
        case 0x40:
            func_ov004_021dbe68(out->key, item->value, length);
            out->keyLength = length;
            break;
        case 0x35:
        case 0x45:
            if (length != 0 && item->value[length - 1] != 0) return -1;
            func_ov004_021dbe68(out->name, item->value, length);
            break;
        default:
            return -1;
        }
        if (item->next == 0) break;
        item = (AossItem *)(block->data + 2 + func_ov004_021dbd1c(item->next));
    }
    return 0;
}
