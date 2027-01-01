#include "ov002_core.h"
#include "game/ov002_field_counts.h"

/* Needs a face-up monster on either side. */
int Ov002_CanActivateEarthshaker(void) {
    int a = Ov002_CountMonstersWithFilters(0, 1, 0);
    int b = Ov002_CountMonstersWithFilters(1, 1, 0);
    return a + b != 0;
}
