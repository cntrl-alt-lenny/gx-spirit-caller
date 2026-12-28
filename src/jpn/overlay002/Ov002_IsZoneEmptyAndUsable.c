#include "../game/ov002_field.h"

extern int Ov002_IsZoneUsable(int player, int slot);

int Ov002_IsZoneEmptyAndUsable(int player, int slot) {
    if (SLOT(player, slot).card.id != 0) {
        return 0;
    }
    return Ov002_IsZoneUsable(player, slot) != 0;
}
