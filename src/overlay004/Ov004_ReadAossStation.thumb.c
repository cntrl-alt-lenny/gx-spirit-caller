#pragma thumb on
#include "ov004_aoss.h"

/* Reads the items describing the access point. */
int Ov004_ReadAossStation(u8 *data, AossStation *out) {
    AossItem *item;
    int length;

    Ov004_AossMemset(out, 0, sizeof(*out));
    item = (AossItem *)data;
    for (;;) {
        length = Ov004_AossNtohs(item->length);
        if (length <= 0) {
            return -1;
        }
        switch (item->type) {
        case 0:
            Ov004_AossMemcpy(out->text0, item->value, length);
            break;
        case 1:
            Ov004_AossMemcpy(out->text1, item->value, length);
            break;
        case 2:
            Ov004_AossMemcpy(out->number, item->value, length);
            break;
        case 3:
        case 4:
            length = Ov004_AossNtohs(item->value[0]);
            if (length <= 0) {
                return -2;
            }
            break;
        case 5:
            gOv004_AossSession.address = Ov004_AossNtohl(Ov004_ReadAossNumber(item->value, length));
            break;
        case 6:
            gOv004_AossSession.netmask = Ov004_AossNtohl(Ov004_ReadAossNumber(item->value, length));
            break;
        default:
            return -1;
        }
        if (item->next == 0) {
            break;
        }
        item = (AossItem *)(data + Ov004_AossNtohs(item->next));
    }
    return 0;
}
