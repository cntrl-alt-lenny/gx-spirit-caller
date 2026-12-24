/* The length of a text in bytes, or 0 without a text. */
#include "../game/ov000_story.h"

int Ov000_GetTextLength(signed char *text) {
    int length = 0;

    if (text == 0) {
        return length;
    }
    while (*text++ != 0) {
        length++;
    }
    return length;
}
