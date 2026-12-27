#include "../game/ov002_command.h"

extern void Ov002_ChangeLifePoints(int gain);

void Ov002_CommandGainLifePoints(void) {
    Ov002_ChangeLifePoints(1);
}
