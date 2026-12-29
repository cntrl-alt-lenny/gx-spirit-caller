#include "../game/ov002_turn.h"
#include "../game/ov002_request.h"

void Ov002_StartPlayerRequest(int player, int kind, u16 first, u16 second) {
    DUEL.requestPlayer = player;
    DUEL.requestKind = kind;
    DUEL.requestValues[0] = first;
    DUEL.requestValues[1] = second;
    Ov002_ActivatePlayerRequest();
}
