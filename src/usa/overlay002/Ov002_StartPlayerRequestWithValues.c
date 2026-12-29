#include "../game/ov002_request_values.h"
#include "../game/ov002_turn.h"
#include "../game/ov002_request.h"

extern void Ov002_CopyDuelBytes(void *destination, void *source, int size);

void Ov002_StartPlayerRequestWithValues(int player, int kind, void *values, int count) {
    TURN.requestPlayer = player;
    TURN.requestKind = kind;
    if (count > 8) {
        count = 8;
    }
    Ov002_CopyDuelBytes(gOv002_RequestValues, values, count * sizeof(u16));
    Ov002_ActivatePlayerRequest();
}
