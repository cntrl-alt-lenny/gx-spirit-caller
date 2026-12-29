/* Where a text begins that is to be in the middle. */
#include "../game/ov000_story.h"

int Ov000_FindCentredX(char *text, int size, int width) {
    return (width >> 1) - (size * Ov000_GetTextLength((signed char *)text) >> 2);
}
