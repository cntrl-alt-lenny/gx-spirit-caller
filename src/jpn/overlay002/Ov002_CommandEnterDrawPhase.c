#include "../game/ov002_command.h"

extern void Ov002_EnterPhase(int phase);

void Ov002_CommandEnterDrawPhase(void) {
    Ov002_EnterPhase(DRAW_PHASE);
}
