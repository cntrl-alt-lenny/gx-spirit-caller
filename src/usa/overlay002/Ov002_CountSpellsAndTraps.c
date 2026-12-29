#include "../game/ov002_field_counts.h"

/* Include the field zone in the count. */

int Ov002_CountSpellsAndTraps(int a) {
    return Ov002_CountSpellsAndTrapsWithFilters(a, 0, 0, 1);
}
