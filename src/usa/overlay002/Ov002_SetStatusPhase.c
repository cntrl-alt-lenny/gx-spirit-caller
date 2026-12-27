#include "../game/ov002_view.h"

/* The first player display starts at half scale. */
void Ov002_SetStatusPhase(Ov002DuelStatus *status, int player, int phase) {
    int previous = status->turnPlayer;

    if (previous != player) {
        int first = (previous < 0) ? 1 : 0;
        status->playerScale = 0x100 - (first << 7);
        status->turnPlayer = player;
    }
    status->previousPhase = status->phase;
    status->phase = phase;
    status->phaseScale = 0x100;
}
