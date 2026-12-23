#pragma thumb on
#include "ov004_warp.h"
/* Turns the settings received into those handed out. Returns 1, or -7 when they make
 * no sense. */
int func_ov004_021e1410(void) {
    int result = 1;
    int i;
    char buffer[0x21];
    func_020aadf8(data_ov004_02292788.name, data_ov004_02292970.name);
    switch (data_ov004_02292970.security) {
    case 0:
        data_ov004_02292788.security = 0;
        break;
    case 1:
        if (data_ov004_02292970.keyIndex == 0) {
            result = -7;
            break;
        }
        data_ov004_02292788.keyIndex = data_ov004_02292970.keyIndex;
        for (i = 0; i < 4; i++) {
            char *key = buffer;     /* with `buffer` used directly the registers differ */
            func_020a7368(key, data_ov004_022929d4[i], 0x20);
            key[0x20] = 0;
            switch ((u32)func_020aaddc(key)) {
            case 0:
                break;
            case 5:
                data_ov004_02292788.security = 1;
                __memcpy(data_ov004_022927b0[i], key, 5);
                break;
            case 10:
                data_ov004_02292788.security = 1;
                func_ov004_021e15a4(data_ov004_022927b0[i], key, 10);
                break;
            case 13:
                data_ov004_02292788.security = 2;
                __memcpy(data_ov004_022927b0[i], key, 13);
                break;
            case 26:
                data_ov004_02292788.security = 2;
                func_ov004_021e15a4(data_ov004_022927b0[i], key, 26);
                break;
            case 16:
                data_ov004_02292788.security = 3;
                __memcpy(data_ov004_022927b0[i], key, 16);
                break;
            case 32:
                data_ov004_02292788.security = 3;
                func_ov004_021e15a4(data_ov004_022927b0[i], key, 32);
                break;
            default:
                result = -7;
                break;
            }
        }
        break;
    case 2:
        data_ov004_02292788.security = 4;
        __memcpy(data_ov004_02292830, &data_ov004_02292a6c, sizeof(data_ov004_02292830));
        break;
    case 3:
        data_ov004_02292788.security = 5;
        __memcpy(data_ov004_02292830, &data_ov004_02292a6c, sizeof(data_ov004_02292830));
        break;
    default:
        result = -7;
        break;
    }
    return result;
}
