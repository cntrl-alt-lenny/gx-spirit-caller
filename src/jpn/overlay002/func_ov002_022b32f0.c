#include "../game/ov002_view.h"

void func_ov002_022b32f0(Ov002DuelStatus *display, int unused) {
    if (display->visible == 0) {
        return;
    }
    if (display->turnPlayer == 0) {
        return;
    }
}
