/* Copies one line out of a text with line breaks. Returns the rest of the text, or 0 when it has
 * fewer lines; then the copy is empty. */
#include "../game/ov000_story.h"

char *Ov000_CopyLine(char *text, int line, char *dest) {
    int i;

    for (i = 0; i < line; i++) {
        int found = 0;
        while (text != 0 && !found) {
            char c = *text;
            switch (c) {
            case '\0':
                *dest = '\0';
                return 0;
            case '\n':
                found = 1;
                break;
            }
            text++;
        }
    }
    {
        int done = 0;
        while (text != 0 && !done) {
            char c = *text;
            switch (c) {
            case '\0':
            case '\n':
                *dest = '\0';
                done = 1;
                break;
            default:
                text++;
                *dest++ = c;
                break;
            }
        }
    }
    return text;
}
