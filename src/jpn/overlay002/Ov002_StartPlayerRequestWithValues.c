#include "../game/ov002_turn.h"

extern char gOv002_RequestValues[];
extern void Ov002_CopyDuelBytes(void *destination, void *source, int size);
extern void Ov002_ActivatePlayerRequest(void);

void Ov002_StartPlayerRequestWithValues(int player, int kind, void *values, int count) {
    TURN.requestPlayer = player;
    TURN.requestKind = kind;
    if (count > 8) {
        count = 8;
    }
    Ov002_CopyDuelBytes(gOv002_RequestValues, values, count * sizeof(u16));
    Ov002_ActivatePlayerRequest();
}
