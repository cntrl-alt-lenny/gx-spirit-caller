#pragma thumb on
#include "ov004_warp.h"
/* Reads the settings the access point hands out. Returns 1 if there is a name. */
int func_ov004_021e1674(WarpMessage *message) {
    u8 *position = message->items;
    u8 *end;
    int result = 0;
    int type;
    int length;
    u16 isBinary;
    int i;
    u16 keyLength;
    char *out;
    u8 *data;
    end = position + WARP_SWAP16(message->length);
    while ((data = func_ov004_021e1ce0(&position, end, &type, &length)) != 0) {
        switch (type) {
        case 0x201:
            __builtin__clear(data_ov004_02292870.settings.name,
                             sizeof(data_ov004_02292870.settings.name));
            func_020a7368(data_ov004_02292870.settings.name, data, length);
            result = 1;
            break;
        case 0x202:
            data_ov004_02292870.settings.security = WARP_SWAP16(*(u16 *)data);
            break;
        case 0x203:
            isBinary = WARP_SWAP16(*(u16 *)data);
            for (i = 0; i < 4; i++) data_ov004_02292870.settings.keys[i].isBinary = isBinary;
            break;
        case 0x204:
            keyLength = WARP_SWAP16(*(u16 *)data);
            for (i = 0; i < 4; i++) data_ov004_02292870.settings.keys[i].length = keyLength;
            break;
        case 0x205:
            data_ov004_02292870.settings.keyIndex = WARP_SWAP16(*(u16 *)data);
            break;
        case 0x206:
        case 0x207:
        case 0x208:
        case 0x209:
            func_020a73d4(data_ov004_02292870.settings.keys[type - 0x206].key, 0, 0x20);
            if (data_ov004_02292870.settings.keys[0].isBinary == 1) {
                out = data_ov004_02292870.settings.keys[type - 0x206].key;
                for (i = 0; i < length; i++) out += func_ov004_021df3b0(out, *(s8 *)data++);
            } else {
                func_020a7368(data_ov004_02292870.settings.keys[type - 0x206].key, data, length);
            }
            break;
        case 0x20a:
            __builtin__clear(&data_ov004_02292870.settings.wpaKey,
                             sizeof(data_ov004_02292870.settings.wpaKey));
            func_020a7368(data_ov004_02292870.settings.wpaKey.text, data, length);
            break;
        }
    }
    return result;
}
