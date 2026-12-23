#pragma thumb on
#include "ov004_aoss.h"
/* Joins a network: looks for its name, then connects to what was found. */
extern AossWepHeader data_ov004_02292410;
extern u8 data_ov004_02292412[];
extern WMBssDesc data_ov004_02292480;
extern void WCM_ClearApList(void);

int func_ov004_021de288(AossJoin *join, AossScanList *out) {
    int running;
    int result;
    int tries;
    int connected;
    u32 mode;
    u32 message;
    OSAlarm alarm;

    running = 1;
    connected = 0;
    result = -1;
    if (join->security == 0) mode = 0x80000;
    else if (join->security == 1) mode = 0xc0000;
    MI_CpuFill8(&data_ov004_02292410, 0, 0x60);
    if (join->keyLength == 5) data_ov004_02292410.size = 1;
    else if (join->keyLength == 13) data_ov004_02292410.size = 2;
    else if (join->keyLength == 16) data_ov004_02292410.size = 3;
    else return -1;
    data_ov004_02292410.index = 0;
    func_02094688(join->key, data_ov004_02292412, join->keyLength);
    WCM_ClearApList();
    if (func_ov004_021deb84(0, join->name, join->nameLength, 0x30bffe) != 0) {
        tries = 0;
        OS_CreateAlarm(&alarm);
        OS_SetAlarm(&alarm, MS_TO_TICKS(8000), func_ov004_021de7e4, (void *)18);
        mode |= 0x30000;
        do {
            OS_ReceiveMessage(&data_ov004_022923f0, &message, 1);
            switch (message) {
            case 18:
                if (!connected) running = 0;
                break;
            case 5:
                if (!connected) {
                    func_020933bc(&alarm);
                    if (func_ov004_021dec98(&data_ov004_02292480, 1) != 1) {
                        running = 0;
                        break;
                    }
                    func_ov004_021de81c(join, &data_ov004_02292480);
                    if (func_ov004_021de9e8(&data_ov004_02292480, &data_ov004_02292410, mode) == 0) {
                        running = 0;
                        break;
                    }
                    connected = 1;
                }
                break;
            case 10:
                func_ov004_021de81c(join, &data_ov004_02292480);
                if (func_ov004_021de9e8(&data_ov004_02292480, &data_ov004_02292410, mode) == 0) running = 0;
                break;
            case 12:
                result = 0;
                running = 0;
                break;
            case 13:
                tries++;
                if (tries < 3) {
                    if (func_ov004_021de9e8(&data_ov004_02292480, &data_ov004_02292410, mode) == 0) running = 0;
                } else {
                    running = 0;
                }
                break;
            case 4:
            case 8:
            case 19:
                break;
            default:
                running = 0;
                break;
            }
        } while (running);
        func_020933bc(&alarm);
        while (OS_ReceiveMessage(&data_ov004_022923f0, &message, 0) == 1) {}
    }
    func_ov004_021de80c(out, &data_ov004_02292480, result == 0 ? 1 : 0);
    return result;
}
