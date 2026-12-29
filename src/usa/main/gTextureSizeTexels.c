#include "../game/display_tables.h"

/* Script_DrawModelVertices converts the two texture size codes to texels before scaling the
 * coordinates. */

int gTextureSizeTexels[8] = {
    8, 16, 32, 64, 128, 256, 512, 1024,
};
