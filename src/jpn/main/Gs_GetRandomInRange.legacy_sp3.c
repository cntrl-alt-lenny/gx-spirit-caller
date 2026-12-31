/* Gs_GetRandomInRange: a random number from `lower` up to, but not including,
 * `upper`. */

#include "../game/gs_encoding.h"

int Gs_GetRandomInRange(int lower, int upper) {
    int range = upper - lower;
    int offset;
    if (range == 0) {
        return lower;
    }
    offset = Gs_NextRandom() % range;
    return offset + lower;
}
