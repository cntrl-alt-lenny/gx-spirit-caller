#include "../game/ov002_chain.h"

extern int Ov002_CanMoveSlotByEffect(Ov002Effect *effect, int player, int slot, int destination,
        int destroys);

unsigned int Ov002_FilterMovableSlots(Ov002Effect *a, unsigned int mask, int b, int c)
{
    int i;
    int j;
    unsigned int result;
    int base;

    result = 0;
    i = 0;
    base = 0;
    do {
        for (j = 0; j <= 10; j++) {
            int bit = j + base;
            if (mask & (1 << bit)) {
                if (Ov002_CanMoveSlotByEffect(a, i, j, b, c) != 0) {
                    result |= 1 << bit;
                }
            }
        }
        i++;
        base += 16;
    } while (i < 2);
    return result;
}
