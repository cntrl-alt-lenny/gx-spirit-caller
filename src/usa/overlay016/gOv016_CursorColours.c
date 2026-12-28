#include "game/types.h"

/* Five colours of the cursor on the lower screen, from dark to light. The 0 only fills up to a
 * multiple of 4 bytes; ov016_core.h declares the colours without it, so this file does not include
 * that header. */
const u16 gOv016_CursorColours[] = {
    0x0863, 0x114b, 0x0eb9, 0x031f, 0x13bf, 0,
};
