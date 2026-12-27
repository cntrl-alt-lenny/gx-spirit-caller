#include "../game/text.h"

/* The call after the last character reports completion. */
int Text_UpdateTyping(TextState *text) {
    int finished = 0;

    if (text->rest == 0) {
        return 1;
    }
    if (text->timer-- == 0) {
        text->timer = text->delay;
        if (text->draw != 0) {
            text->draw(text, text->rest, text->tiles, text->startX, text->y, text->size);
            text->cursor = text->x - text->startX;
            if (*text->rest == 0) {
                text->rest = 0;
            }
        }
    } else {
        finished = 0;
    }
    return finished;
}
