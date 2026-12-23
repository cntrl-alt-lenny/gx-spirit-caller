#include "ov004_wifi.h"

/* What the callback is told. */
enum {
    MOVE_FOUND,         /* also sent for an event that came without a callback */
    MOVE_LEFT,
    MOVE_DONE,
    MOVE_BROKEN_OFF,
    MOVE_FAILED
};

static inline void CopyHalfwords(const void *from, void *to, u32 size) {
    MIi_CpuCopy16(from, to, size);
}

/* Task that runs the link and reports what happens on it. */
void func_ov004_021e7df8(UiTask *task, void *arg) {
    u8 state;
    u8 changed;

    func_ov004_021fd31c();
    if (data_ov004_022938f4->missedEvent && !data_ov004_022938f4->closing) {
        if (data_ov004_022938f4->callback) {
            data_ov004_022938f4->callback(MOVE_FOUND);
        }
        return;
    }
    func_ov004_021fd2d4(&state, &changed);
    switch (state) {
    case LINK_START:
    case LINK_START + 1:
    case LINK_SEARCH:
    case LINK_SEARCH + 1:
        break;
    case LINK_FOUND:
        if (!changed) {
            return;
        }
        CopyHalfwords(func_ov004_021fd2c4(), &data_ov004_022938f4->consoleInfo, sizeof(ConsoleInfo));
        if (data_ov004_022938f4->callback == 0) {
            data_ov004_022938f4->missedEvent = 1;
            return;
        }
        data_ov004_022938f4->callback(MOVE_FOUND);
        break;
    case LINK_LEFT:
        if (!changed) {
            return;
        }
        if (data_ov004_022938f4->callback == 0) {
            data_ov004_022938f4->missedEvent = 1;
            return;
        }
        data_ov004_022938f4->callback(MOVE_LEFT);
        break;
    case LINK_STOPPED:
    case LINK_BROKEN_OFF:
        if (!changed) {
            return;
        }
        if (data_ov004_022938f4->callback == 0) {
            data_ov004_022938f4->missedEvent = 1;
            return;
        }
        data_ov004_022938f4->callback(MOVE_BROKEN_OFF);
        break;
    case LINK_ENDED:
    case LINK_FAILED:
        if (!changed) {
            return;
        }
        if (data_ov004_022938f4->callback == 0) {
            data_ov004_022938f4->missedEvent = 1;
            return;
        }
        data_ov004_022938f4->callback(MOVE_FAILED);
        break;
    case LINK_DONE:
        if (!changed) {
            return;
        }
        if (data_ov004_022938f4->callback == 0) {
            data_ov004_022938f4->missedEvent = 1;
            return;
        }
        data_ov004_022938f4->callback(MOVE_DONE);
        break;
    case LINK_CLOSED:
        func_ov004_0220084c(0, task);
        func_ov004_021ff6cc(&data_ov004_022938f4);
        break;
    }
}
