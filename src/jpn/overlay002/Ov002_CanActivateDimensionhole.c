#include "../game/ov002_effect_steps.h"
#include "../game/ov002_card_search.h"

/* Only as an off-field trigger. The value holds a copy number from bit 3 up: that copy must be
 * removed from play, with 0x40 in the low byte of its removed value. */
int Ov002_CanActivateDimensionhole(Ov002Effect *effect) {
    u32 location;
    int player;
    int area;
    u16 index;

    if (effect->category != OFF_FIELD_TRIGGER) {
        return 0;
    }
    location = Ov002_FindCard(effect->value >> 3);
    player = (u8)location;
    area = (u8)((u16)location >> 8);
    index = location >> 16;
    if (area == REMOVED) {
        if ((u8)DUEL.players[player & 1].removedValues[index] == 0x40) {
            return 1;
        }
    }
    return 0;
}
