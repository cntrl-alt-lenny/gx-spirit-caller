#include "../game/ov002_turn.h"

extern void Ov002_ActivatePlayerRequest(void);

void Ov002_StartPlayerRequest(int player, int kind, u16 first, u16 second) {
    DUEL.requestPlayer = player;
    DUEL.requestKind = kind;
    DUEL.requestValues[0] = first;
    DUEL.requestValues[1] = second;
    Ov002_ActivatePlayerRequest();
}
