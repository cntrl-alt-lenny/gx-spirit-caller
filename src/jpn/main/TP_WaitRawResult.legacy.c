#include "../game/touch_panel.h"

typedef union {
    TpWork input;
    struct {
        void (*callback)(int, int, int);
        TouchSample sample;
    };
} TouchDriver;

extern TouchDriver gTpWork;

/* Leave the output untouched if the single sample request failed. */
int TP_WaitRawResult(TouchSample *out) {
    TP_WaitBusy(1);
    if (gTpWork.input.errors & 1) {
        return 1;
    }
    *out = gTpWork.sample;
    return 0;
}
