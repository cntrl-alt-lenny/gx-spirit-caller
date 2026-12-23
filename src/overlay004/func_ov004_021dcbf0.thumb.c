#pragma thumb on
#include "ov004_aoss.h"
/* Reads the items describing the access point. */
int func_ov004_021dcbf0(u8 *data, AossStation *out) {
    AossItem *item;
    int length;
    func_ov004_021dbe5c(out, 0, sizeof(*out));
    item = (AossItem *)data;
    for (;;) {
        length = func_ov004_021dbd1c(item->length);
        if (length <= 0) return -1;
        switch (item->type) {
        case 0:
            func_ov004_021dbe68(out->text0, item->value, length);
            break;
        case 1:
            func_ov004_021dbe68(out->text1, item->value, length);
            break;
        case 2:
            func_ov004_021dbe68(out->number, item->value, length);
            break;
        case 3:
        case 4:
            length = func_ov004_021dbd1c(item->value[0]);
            if (length <= 0) return -2;
            break;
        case 5:
            data_ov004_02291630.address = func_ov004_021dbd34(func_ov004_021dcbcc(item->value, length));
            break;
        case 6:
            data_ov004_02291630.netmask = func_ov004_021dbd34(func_ov004_021dcbcc(item->value, length));
            break;
        default:
            return -1;
        }
        if (item->next == 0) break;
        item = (AossItem *)(data + func_ov004_021dbd1c(item->next));
    }
    return 0;
}
