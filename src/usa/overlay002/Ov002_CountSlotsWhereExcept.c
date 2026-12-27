#include "../game/ov002_chain.h"

int Ov002_CountSlotsWhereExcept(void *effect, Ov002SlotTest test, int exceptLocation) {
    int count = 0;
    int player;

    EFFECTS.recheckingSlot = 0;

    player = 0;
    do {
        int slot = 0;
        do {
            unsigned short packed = (unsigned char)player | ((unsigned char)slot << 8);
            if (exceptLocation != packed) {
                if (((SLOT(player, slot).flags >> 2) & 1) == 0) {
                    if (test(effect, player, slot) != 0) {
                        count++;
                    }
                }
            }
            slot++;
        } while (slot <= FIELD_SLOT);
        player++;
    } while (player < 2);

    return count;
}
