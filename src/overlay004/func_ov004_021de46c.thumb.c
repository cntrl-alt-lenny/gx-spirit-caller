#pragma thumb on
#include "ov004_aoss.h"
/* Scans for networks and returns the list in newly allocated memory. */
int func_ov004_021de46c(AossScanList **out) {
    int result;
    int running;
    AossBssDesc *buffer;
    AossBssDesc *desc;
    AossScanList *list;
    int ending;
    int count;
    int tries;
    int i;
    u32 message;
    AossAlarm alarm;

    ending = 0;
    result = -1;
    running = 1;
    count = 0;
    tries = 0;
    if (data_ov004_022923d0 == 0 || data_ov004_022923dc == 0) return -1;
    desc = data_ov004_022923d0(0x40 * sizeof(AossBssDesc));
    if (desc == 0) return -1;
    buffer = desc;
    if (func_ov004_021deb85_unk(0, 0, 0, 0x30bffe) != 0) {
        func_0209360c(&alarm);
        func_02093454(&alarm, AOSS_TICKS(8000), data_ov004_021de7e5, (void *)19);
        do {
            func_020924c0(&data_ov004_022923f0, &message, 1);
            switch (message) {
            case 19:
                if (!ending) {
                    if (tries != 0) count = func_ov004_021dec99_unk(desc, 0x40);
                    if (func_ov004_021deb41_unk() == 0) goto stop;
                    ending = 1;
                }
                break;
            case 5:
                if (!ending) {
                    if (tries < 8) {
                        tries++;
                    } else {
                        count = func_ov004_021dec99_unk(desc, 0x40);
                        if (func_ov004_021deb41_unk() == 0) goto stop;
                        ending = 1;
                    }
                }
                break;
            case 10:
                running = 0;
                result = 0;
                break;
            case 4:
            case 8:
            case 18:
                break;
            case 12:
            case 13:
            default:
                goto stop;
            }
        } while (running);
        if (count != 0) {
            list = data_ov004_022923d0((count - 1) * sizeof(AossScanEntry) + sizeof(AossScanList));
            if (list == 0) goto stop;
        } else {
            list = data_ov004_022923d0(sizeof(AossScanList));
            if (list == 0) goto stop;
        }
        *out = list;
        list->count = count;
        for (i = 0; i < count; i++) {
            func_ov004_021de851_unk(desc, &list->entries[i]);
            desc++;
        }
stop:
        func_020933bc(&alarm);
        while (func_020924c0(&data_ov004_022923f0, &message, 0) == 1) {}
    }
    data_ov004_022923dc(buffer);
    return result;
}
