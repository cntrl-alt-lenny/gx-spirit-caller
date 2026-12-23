#include "ov004_wifi.h"

#define MS_TO_TICKS(ms) ((u64)(33514 * (ms) / 64))

extern const u8 data_ov004_022096b0[];

extern u64 func_02092fc8(void);

/* Ends the search three seconds after it began and reports what was heard:
 * 0 no connector, 1 only registered ones, 2 registered and new ones. If only
 * new ones were heard, nothing is reported. */
void func_ov004_021f9614(UiTask *task, void *arg) {
    int i;
    BOOL registered;
    BOOL free;
    u64 now = func_02092fc8();

    if (now < data_ov004_022939e0->scanStart + MS_TO_TICKS(3000)) {
        return;
    }
    free = FALSE;
    registered = FALSE;
    for (i = 0; i < USBAP_MAX; i++) {
        if (func_020a734c(data_ov004_022939e0->aps[i].mac, data_ov004_022096b0, USBAP_MAC_LENGTH) != 0) {
            if (data_ov004_022939e0->aps[i].registered) {
                registered = TRUE;
            } else {
                free = TRUE;
            }
        }
    }
    if (registered && free) {
        if (data_ov004_022939e0->callback) {
            data_ov004_022939e0->callback(2);
        }
    } else if (registered) {
        if (data_ov004_022939e0->callback) {
            data_ov004_022939e0->callback(1);
        }
    } else if (!free) {
        if (data_ov004_022939e0->callback) {
            data_ov004_022939e0->callback(0);
        }
    }
    data_ov004_022939e0->task = 0;
    data_ov004_022939e0->closed = 1;
    func_ov004_0220084c(0, task);
}
