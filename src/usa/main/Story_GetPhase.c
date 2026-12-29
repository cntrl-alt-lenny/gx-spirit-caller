#include "../game/story_events.h"

int Story_GetPhase(int chapter) {
    if (chapter < 3) {
        return 1;
    }
    if (chapter < 7) {
        return 2;
    }
    if (chapter < 18) {
        return 3;
    }
    if (chapter < 24) {
        return 4;
    }
    if (chapter < 34) {
        return 5;
    }
    if (chapter < 40) {
        return 6;
    }
    if (chapter < 45) {
        return 7;
    }
    return 8;
}
