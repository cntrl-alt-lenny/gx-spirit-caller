#include "../game/ov002_view.h"

void Ov002_UpdateTurnPlayerStub(Ov002StatusPanel *display, int unused) {
    if (display->visible == 0) {
        return;
    }
    if (display->turnPlayer == 0) {
        return;
    }
}
