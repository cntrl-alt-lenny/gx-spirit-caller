#pragma thumb on
#include "ov004_aoss.h"
/* Reads the items of a WEP network. */
int func_ov004_021dca68(AossBlock *block, AossWepNetwork *out) {
    AossItem *item = (AossItem *)(block->data + 2);
    u32 length;
    for (;;) {
        length = func_ov004_021dbd1c(item->length);
        switch (item->type) {
        case 0x10:
        case 0x11:
        case 0x12:
        case 0x13:
            if (length > 5) return -1;
            break;
        case 0x20:
        case 0x21:
        case 0x22:
        case 0x23:
            if (length > 13) return -1;
            break;
        case 0x15:
        case 0x25:
            if (length > 0x21) return -1;
            break;
        }
        switch (item->type) {
        case 0x10:
        case 0x20:
            func_ov004_021dbe68(out->keys[0], item->value, length);
            out->keyLength = length;
            break;
        case 0x11:
        case 0x21:
            func_ov004_021dbe68(out->keys[1], item->value, length);
            out->keyLength = length;
            break;
        case 0x12:
        case 0x22:
            func_ov004_021dbe68(out->keys[2], item->value, length);
            out->keyLength = length;
            break;
        case 0x13:
        case 0x23:
            func_ov004_021dbe68(out->keys[3], item->value, length);
            out->keyLength = length;
            break;
        case 0x15:
        case 0x25:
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
