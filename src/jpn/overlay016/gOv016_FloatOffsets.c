#include "../game/ov016_core.h"

/* How far a spirit floats from its place; each step lasts eight frames. */
const int gOv016_FloatOffsets[8] = {
    0, 1, 2, 1, 0, -1, -2, -1,
};
