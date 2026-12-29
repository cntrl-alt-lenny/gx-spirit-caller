#include "../game/ov002_view.h"

void Ov002_EnableDuelStatus(Ov002DuelStatus *status, int enabled) {
    status->enabled = enabled;
    if (!enabled) {
        return;
    }
    Ov002_SetDuelStatusVisible(status, status->visible);
}
