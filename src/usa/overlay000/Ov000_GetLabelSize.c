/* The size in tiles; the width is rounded up to whole sprites. */
#include "../game/ov000_story.h"

void Ov000_GetLabelSize(const Label *label, int *width, int *height) {
    *width = (label->width + 3) & ~3;
    *height = label->height;
}
