#include "../game/ov002_command.h"
#include "../game/ov002_costs.h"

void Ov002_CommandLoseLifePoints(void) {
    Ov002_ChangeLifePoints(0);
}
