#pragma thumb on
#include "ov004_warp.h"

/* Turns the settings received into those handed out. Returns 1, or -7 when they make
 * no sense. */
int Ov004_ConvertWarpSettings(void) {
    int result = 1;
    int i;
    char buffer[0x21];

    strcpy(gOv004_WarpSettings.name, gOv004_WarpReceived.settings.name);
    switch (gOv004_WarpReceived.settings.security) {
    case 0:
        gOv004_WarpSettings.security = 0;
        break;
    case 1:
        if (gOv004_WarpReceived.settings.keyIndex == 0) {
            result = -7;
            break;
        }
        gOv004_WarpSettings.keyIndex = gOv004_WarpReceived.settings.keyIndex;
        for (i = 0; i < 4; i++) {
            char *key = buffer;     /* with `buffer` used directly the registers differ */
            memcpy(key, gOv004_WarpReceived.settings.keys[i].key, 0x20);
            key[0x20] = 0;
            switch ((u32)Runtime_GetStringLength(key)) {
            case 0:
                break;
            case 5:
                gOv004_WarpSettings.security = 1;
                __memcpy(gOv004_WarpSettings.wepKeys[i], key, 5);
                break;
            case 10:
                gOv004_WarpSettings.security = 1;
                Ov004_ParseWarpHex(gOv004_WarpSettings.wepKeys[i], key, 10);
                break;
            case 13:
                gOv004_WarpSettings.security = 2;
                __memcpy(gOv004_WarpSettings.wepKeys[i], key, 13);
                break;
            case 26:
                gOv004_WarpSettings.security = 2;
                Ov004_ParseWarpHex(gOv004_WarpSettings.wepKeys[i], key, 26);
                break;
            case 16:
                gOv004_WarpSettings.security = 3;
                __memcpy(gOv004_WarpSettings.wepKeys[i], key, 16);
                break;
            case 32:
                gOv004_WarpSettings.security = 3;
                Ov004_ParseWarpHex(gOv004_WarpSettings.wepKeys[i], key, 32);
                break;
            default:
                result = -7;
                break;
            }
        }
        break;
    case 2:
        gOv004_WarpSettings.security = 4;
        __memcpy(gOv004_WarpSettings.wpaKey, gOv004_WarpReceived.settings.wpaKey.text,
                 sizeof(gOv004_WarpSettings.wpaKey));
        break;
    case 3:
        gOv004_WarpSettings.security = 5;
        __memcpy(gOv004_WarpSettings.wpaKey, gOv004_WarpReceived.settings.wpaKey.text,
                 sizeof(gOv004_WarpSettings.wpaKey));
        break;
    default:
        result = -7;
        break;
    }
    return result;
}
