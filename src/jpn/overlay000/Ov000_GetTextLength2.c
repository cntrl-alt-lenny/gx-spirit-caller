/* The length of a text in bytes, like Ov000_GetTextLength; 0 for no text. */
#include "../game/ov000_story.h"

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
