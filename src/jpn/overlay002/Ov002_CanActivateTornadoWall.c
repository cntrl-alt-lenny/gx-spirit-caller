#include "game/card_ids.h"
#include "../game/ov002_slot_stats.h"

int Ov002_CanActivateTornadoWall(int _unused, int b, int c, int d) {
    return Ov002_IsCurrentFieldSpell(UMI);
}
