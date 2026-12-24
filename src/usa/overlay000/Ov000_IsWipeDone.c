#include "../game/ov000_story.h"

int Ov000_IsWipeDone(void) {
    return gOv000_Story.background.wipeTime == 0;
}
