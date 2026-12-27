#include "../game/ov002_command.h"

extern void Ov002_EnterPhase(int phase);

void Ov002_CommandEnterMainPhaseOne(void) {
    Ov002_EnterPhase(MAIN_PHASE_1);
}
