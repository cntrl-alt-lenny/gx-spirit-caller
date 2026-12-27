#include "../game/ov002_command.h"

extern void Ov002_EnterPhase(int phase);

void Ov002_CommandEnterEndPhase(void) {
    Ov002_EnterPhase(END_PHASE);
}
