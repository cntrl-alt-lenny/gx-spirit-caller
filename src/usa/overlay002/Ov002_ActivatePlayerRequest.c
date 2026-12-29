#include "../game/ov002_turn.h"
#include "../game/ov002_request.h"

void Ov002_ActivatePlayerRequest(void) {
    DUEL.requestActive = 1;
    DUEL.requestState = 0;
    DUEL.requestRemote = 0;
    if (DUEL.requestPlayer != (DUEL_INFO.localPlayer ^ 1)) {
        return;
    }
    if (DUEL.linked == 0) {
        return;
    }
    LINK_BUFFER.answerReady = 0;
    DUEL.requestRemote = 2;
}
