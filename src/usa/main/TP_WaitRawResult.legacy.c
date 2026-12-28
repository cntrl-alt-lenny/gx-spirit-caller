extern void TP_WaitBusy(int mask);

#include "game/touch_panel.h"
struct S0209a1b8 {
    unsigned char pad0[4];
    TouchSample sample;
    unsigned char pad0c[0x34 - 0xc];
    unsigned short f34;
};
extern struct S0209a1b8 gTpWork;

int TP_WaitRawResult(TouchSample *out) {
    TP_WaitBusy(1);
    if (gTpWork.f34 & 1) {
        return 1;
    }
    *out = gTpWork.sample;
    return 0;
}
