#include "ov004_wifi.h"

#define MS_TO_TICKS(ms) ((u64)(33514 * (ms) / 64))

extern const u8 data_ov004_02209910[];

extern u64 func_020930b0(void);

/* Ends the search three seconds after it began and reports what was heard:
 * 0 no connector, 1 only registered ones, 2 registered and new ones. If only
 * new ones were heard, nothing is reported. */
void func_ov004_021f9874(UiTask *task, void *arg) {
    int i;
    BOOL registered;
    BOOL free;
    u64 now = func_020930b0();

    if (now < data_ov004_02293c40->scanStart + MS_TO_TICKS(3000)) {
        return;
    }
    free = FALSE;
    registered = FALSE;
    for (i = 0; i < USBAP_MAX; i++) {
        if (func_020a7440(data_ov004_02293c40->aps[i].mac, data_ov004_02209910, USBAP_MAC_LENGTH) != 0) {
            if (data_ov004_02293c40->aps[i].registered) {
                registered = TRUE;
            } else {
                free = TRUE;
            }
        }
    }
    if (registered && free) {
        if (data_ov004_02293c40->callback) {
            data_ov004_02293c40->callback(2);
        }
    } else if (registered) {
        if (data_ov004_02293c40->callback) {
            data_ov004_02293c40->callback(1);
        }
    } else if (!free) {
        if (data_ov004_02293c40->callback) {
            data_ov004_02293c40->callback(0);
        }
    }
    data_ov004_02293c40->task = 0;
    data_ov004_02293c40->closed = 1;
    func_ov004_02200aac(0, task);
}
