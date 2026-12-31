/* Where a text begins that is to be in the middle. Each byte counts as half the size of the
 * letters; a Japanese letter has two. */
#include "../game/ov000_story.h"

int Ov000_FindCentredX(char *text, int size, int width) {
    return (width >> 1) - (size * Ov000_GetTextLength((signed char *)text) >> 2);
}
