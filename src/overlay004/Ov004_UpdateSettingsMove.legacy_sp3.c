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

/* Task: runs the link and reports what happens on it. */
void Ov004_UpdateSettingsMove(UiTask *task, void *arg) {
    u8 state;
    u8 changed;

    Ov004_StepMove();
    if (gOv004_SettingsMove->missedEvent && !gOv004_SettingsMove->closing) {
        if (gOv004_SettingsMove->callback) {
            gOv004_SettingsMove->callback(MOVE_FOUND);
        }
        return;
    }
    Ov004_PollMoveStateChange(&state, &changed);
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
        CopyHalfwords(Ov004_GetMoveChildInfo(), &gOv004_SettingsMove->consoleInfo,
                      sizeof(PlayerLabel));
        if (gOv004_SettingsMove->callback == 0) {
            gOv004_SettingsMove->missedEvent = TRUE;
            return;
        }
        gOv004_SettingsMove->callback(MOVE_FOUND);
        break;
    case LINK_LEFT:
        if (!changed) {
            return;
        }
        if (gOv004_SettingsMove->callback == 0) {
            gOv004_SettingsMove->missedEvent = TRUE;
            return;
        }
        gOv004_SettingsMove->callback(MOVE_LEFT);
        break;
    case LINK_STOPPED:
    case LINK_BROKEN_OFF:
        if (!changed) {
            return;
        }
        if (gOv004_SettingsMove->callback == 0) {
            gOv004_SettingsMove->missedEvent = TRUE;
            return;
        }
        gOv004_SettingsMove->callback(MOVE_BROKEN_OFF);
        break;
    case LINK_ENDED:
    case LINK_FAILED:
        if (!changed) {
            return;
        }
        if (gOv004_SettingsMove->callback == 0) {
            gOv004_SettingsMove->missedEvent = TRUE;
            return;
        }
        gOv004_SettingsMove->callback(MOVE_FAILED);
        break;
    case LINK_DONE:
        if (!changed) {
            return;
        }
        if (gOv004_SettingsMove->callback == 0) {
            gOv004_SettingsMove->missedEvent = TRUE;
            return;
        }
        gOv004_SettingsMove->callback(MOVE_DONE);
        break;
    case LINK_CLOSED:
        Ov004_RemoveTask(UI_TASKS_FRAME, task);
        Ov004_FreeAndClear(&gOv004_SettingsMove);
        break;
    }
}
