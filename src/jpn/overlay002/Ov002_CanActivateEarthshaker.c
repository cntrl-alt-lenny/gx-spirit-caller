/* Ov002_CanActivateEarthshaker: 1 iff either player's type-1 query (Ov002_CountMonstersWithFilters)
 * is non-zero. */
#include "ov002_core.h"
#include "../game/ov002_field_counts.h"

int Ov002_CanActivateEarthshaker(void) {
    int a = Ov002_CountMonstersWithFilters(0, 1, 0);
    int b = Ov002_CountMonstersWithFilters(1, 1, 0);
    return a + b != 0;
}
