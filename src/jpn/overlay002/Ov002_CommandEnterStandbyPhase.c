#include "../game/ov002_command.h"

extern void Ov002_EnterPhase(int phase);

void Ov002_CommandEnterStandbyPhase(void) {
    Ov002_EnterPhase(STANDBY_PHASE);
}
