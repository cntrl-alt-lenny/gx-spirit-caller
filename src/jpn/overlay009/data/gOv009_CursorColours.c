#include "../../game/ov009_core.h"

#define RGB5(r, g, b) ((r) | ((g) << 5) | ((b) << 10))

/* Ov009_PulseColours blends these five colours towards white. */
const Ov009CursorColours gOv009_CursorColours = {
    {
        RGB5(3, 3, 2),
        RGB5(11, 10, 4),
        RGB5(25, 21, 3),
        RGB5(31, 24, 0),
        RGB5(31, 29, 4),
    },
};
