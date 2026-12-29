#include "../game/ov002_field.h"
#include "../game/ov002_field_counts.h"

int Ov002_CountSlotsPassingTest(int (*test)(int, int, int)) {
    int count = 0;
    int player, slot;

    for (player = 0; player < 2; player++) {
        for (slot = 0; slot <= FIELD_SLOT; slot++) {
            if (test(player, slot, 0) != 0) {
                count++;
            }
        }
    }
    return count;
}
