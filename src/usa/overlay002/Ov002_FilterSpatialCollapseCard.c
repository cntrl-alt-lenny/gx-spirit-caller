#include "../game/ov002_turn.h"
#include "../game/ov002_battle.h"
#include "../game/ov002_selection.h"

int Ov002_FilterSpatialCollapseCard(int player, int area, int index) {
    u16 excluded, location;
    int opposingEffect;

    if (player == TURN.requestPlayer) {
        area = area + index;
        if (area <= FIELD_SLOT) {
            if (SLOT(player, area).card.id == 0) {
                return 0;
            }
            excluded = REQUEST.values[1];
            location = (u8)player | ((u8)area << 8);
            if (excluded == location) {
                return 0;
            }
            opposingEffect = (player != (excluded & 0xff));
            return Ov002_IsUnaffectedByTrap(player, area, opposingEffect) ? 0 : PICK_TARGET_MASK;
        }
    }
    return 0;
}
