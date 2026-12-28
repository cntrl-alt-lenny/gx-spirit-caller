#include "../game/ov000_story.h"

int Ov000_HasTextLeft(void) {
    return Text_IsFinished(&gOv000_Story_TextState) == 0;
}
