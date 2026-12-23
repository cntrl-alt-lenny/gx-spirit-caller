#include "ov004_setup_ui.h"

#define CONSOLE_INFO_SIZE 22

/* States of the link to the other console that matter here. */
enum {
    LINK_START = 1,
    LINK_SEARCH = 3,
    LINK_FOUND = 5,
    LINK_DONE = 12,
    LINK_ACCEPTED = 13,
    LINK_REFUSED = 20,
    LINK_REFUSED_LATE = 23,
    LINK_FAILED = 26,
    LINK_LOST = 29,
    LINK_CLOSED = 34
};

/* What the callback is told. */
enum {
    MOVE_FOUND,
    MOVE_ACCEPTED,
    MOVE_DONE,
    MOVE_REFUSED,
    MOVE_FAILED
};

/* Work memory for moving the settings to another DS. */
typedef struct {
    u8 link[0x1e280];
    u8 consoleInfo[CONSOLE_INFO_SIZE];
    u8 reserved1e296[2];
    void (*callback)(int event);
    u32 reserved1e29c;
    u8 cancelled;
    u8 closing;
} SettingsMove;

extern SettingsMove *data_ov004_02293b54;

/* Runs the link for one frame. */
extern void func_ov004_021fd57c(void);
/* The link's state, and whether it is a new one. */
extern void func_ov004_021fd534(u8 *state, u8 *changed);
/* What the other console says about itself. */
extern const void *func_ov004_021fd524(void);
extern void func_020944a4(const void *from, void *to, u32 size);

static inline void CpuCopy8(const void *from, void *to, u32 size) {
    func_020944a4(from, to, size);
}

/* Task that runs the link and reports what happens on it. */
void func_ov004_021e800c(UiTask *task) {
    u8 state;
    u8 changed;

    func_ov004_021fd57c();
    if (data_ov004_02293b54->cancelled && !data_ov004_02293b54->closing) {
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
        CpuCopy8(func_ov004_021fd524(), data_ov004_02293b54->consoleInfo, CONSOLE_INFO_SIZE);
        if (data_ov004_02293b54->callback == 0) {
            data_ov004_02293b54->cancelled = 1;
            return;
        }
        data_ov004_02293b54->callback(MOVE_FOUND);
        break;
    case LINK_ACCEPTED:
        if (!changed) {
            return;
        }
        if (data_ov004_02293b54->callback == 0) {
            data_ov004_02293b54->cancelled = 1;
            return;
        }
        data_ov004_02293b54->callback(MOVE_ACCEPTED);
        break;
    case LINK_REFUSED:
    case LINK_REFUSED_LATE:
        if (!changed) {
            return;
        }
        if (data_ov004_02293b54->callback == 0) {
            data_ov004_02293b54->cancelled = 1;
            return;
        }
        data_ov004_02293b54->callback(MOVE_REFUSED);
        break;
    case LINK_FAILED:
    case LINK_LOST:
        if (!changed) {
            return;
        }
        if (data_ov004_02293b54->callback == 0) {
            data_ov004_02293b54->cancelled = 1;
            return;
        }
        data_ov004_02293b54->callback(MOVE_FAILED);
        break;
    case LINK_DONE:
        if (!changed) {
            return;
        }
        if (data_ov004_02293b54->callback == 0) {
            data_ov004_02293b54->cancelled = 1;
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
