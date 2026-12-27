#pragma thumb on
#include "ov004_warp.h"

/* Reads the settings the access point hands out. Returns 1 if there is a name. */
int Ov004_ReadWarpSettings(WarpMessage *message) {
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
    while ((data = Ov004_GetNextWarpItem(&position, end, &type, &length)) != 0) {
        switch (type) {
        case 0x201:
            __builtin__clear(gOv004_WarpReceived.settings.name,
                             sizeof(gOv004_WarpReceived.settings.name));
            memcpy(gOv004_WarpReceived.settings.name, data, length);
            result = 1;
            break;
        case 0x202:
            gOv004_WarpReceived.settings.security = WARP_SWAP16(*(u16 *)data);
            break;
        case 0x203:
            isBinary = WARP_SWAP16(*(u16 *)data);
            for (i = 0; i < 4; i++) {
                gOv004_WarpReceived.settings.keys[i].isBinary = isBinary;
            }
            break;
        case 0x204:
            keyLength = WARP_SWAP16(*(u16 *)data);
            for (i = 0; i < 4; i++) {
                gOv004_WarpReceived.settings.keys[i].length = keyLength;
            }
            break;
        case 0x205:
            gOv004_WarpReceived.settings.keyIndex = WARP_SWAP16(*(u16 *)data);
            break;
        case 0x206:
        case 0x207:
        case 0x208:
        case 0x209:
            memset(gOv004_WarpReceived.settings.keys[type - 0x206].key, 0, 0x20);
            if (gOv004_WarpReceived.settings.keys[0].isBinary == 1) {
                out = gOv004_WarpReceived.settings.keys[type - 0x206].key;
                for (i = 0; i < length; i++) {
                    out += Ov004_FormatWarpByte(out, *(s8 *)data++);
                }
            } else {
                memcpy(gOv004_WarpReceived.settings.keys[type - 0x206].key, data, length);
            }
            break;
        case 0x20a:
            __builtin__clear(&gOv004_WarpReceived.settings.wpaKey,
                             sizeof(gOv004_WarpReceived.settings.wpaKey));
            memcpy(gOv004_WarpReceived.settings.wpaKey.text, data, length);
            break;
        }
    }
    return result;
}
