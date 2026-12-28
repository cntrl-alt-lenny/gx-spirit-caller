#include "../game/ov017_core.h"

/* How far a spirit floats from its place; each step lasts eight frames. */
const int gOv017_FloatOffsets[8] = {
    0, 1, 2, 1, 0, -1, -2, -1,
};
