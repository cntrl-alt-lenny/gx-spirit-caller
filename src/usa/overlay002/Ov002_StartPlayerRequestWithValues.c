#include "../game/ov002_turn.h"

extern char data_ov002_022d0e2c[];
extern void Ov002_CopyDuelBytes(void *destination, void *source, int size);
extern void Ov002_ActivatePlayerRequest(void);

void Ov002_StartPlayerRequestWithValues(int player, int kind, void *values, int count) {
    TURN.requestPlayer = player;
    TURN.requestKind = kind;
    if (count > 8) {
        count = 8;
    }
    Ov002_CopyDuelBytes(data_ov002_022d0e2c, values, count * sizeof(u16));
    Ov002_ActivatePlayerRequest();
}
