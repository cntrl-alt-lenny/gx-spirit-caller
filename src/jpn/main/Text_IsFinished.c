#include "../game/text.h"

int Text_IsFinished(TextState *text) {
    char *rest = text->rest;
    int active = 0;

    if (rest != 0) {
        active = *rest != 0;
    }
    return active == 0;
}
