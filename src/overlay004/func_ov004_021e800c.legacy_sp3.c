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
    func_020944a4(from, to, size);
}

/* Task that runs the link and reports what happens on it. */
void func_ov004_021e800c(UiTask *task, void *arg) {
    u8 state;
    u8 changed;

    func_ov004_021fd57c();
    if (data_ov004_02293b54->missedEvent && !data_ov004_02293b54->closing) {
        if (data_ov004_02293b54->callback) {
            data_ov004_02293b54->callback(MOVE_FOUND);
        }
        return;
    }
    func_ov004_021fd534(&state, &changed);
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
        CopyHalfwords(func_ov004_021fd524(), &data_ov004_02293b54->consoleInfo, sizeof(ConsoleInfo));
        if (data_ov004_02293b54->callback == 0) {
            data_ov004_02293b54->missedEvent = 1;
            return;
        }
        data_ov004_02293b54->callback(MOVE_FOUND);
        break;
    case LINK_LEFT:
        if (!changed) {
            return;
        }
        if (data_ov004_02293b54->callback == 0) {
            data_ov004_02293b54->missedEvent = 1;
            return;
        }
        data_ov004_02293b54->callback(MOVE_LEFT);
        break;
    case LINK_STOPPED:
    case LINK_BROKEN_OFF:
        if (!changed) {
            return;
        }
        if (data_ov004_02293b54->callback == 0) {
            data_ov004_02293b54->missedEvent = 1;
            return;
        }
        data_ov004_02293b54->callback(MOVE_BROKEN_OFF);
        break;
    case LINK_ENDED:
    case LINK_FAILED:
        if (!changed) {
            return;
        }
        if (data_ov004_02293b54->callback == 0) {
            data_ov004_02293b54->missedEvent = 1;
            return;
        }
        data_ov004_02293b54->callback(MOVE_FAILED);
        break;
    case LINK_DONE:
        if (!changed) {
            return;
        }
        if (data_ov004_02293b54->callback == 0) {
            data_ov004_02293b54->missedEvent = 1;
            return;
        }
        data_ov004_02293b54->callback(MOVE_DONE);
        break;
    case LINK_CLOSED:
        func_ov004_02200aac(0, task);
        func_ov004_021ff92c(&data_ov004_02293b54);
        break;
    }
}
