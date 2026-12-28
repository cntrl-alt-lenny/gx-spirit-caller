#include "../game/ov002_view.h"

int Ov002_IsDuelStatusBusy(Ov002DuelStatus *status) {
    int frame = status->resultBanner;

    if (frame != 0 && frame < 96) {
        return 1;
    }
    return status->panel.changeTimer > 0 || status->playerScale > 0 || status->phaseScale > 0;
}
