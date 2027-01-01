/* The length of a text in bytes; 0 for no text. Ov000_GetTextLength does the same for signed char:
 * the original has both. */
#include "game/ov000_story.h"

int Ov000_GetTextLength2(const char *text) {
    int length = 0;

    if (text == 0) {
        return length;
    }
    while (*text++ != 0) {
        length++;
    }
    return length;
}
