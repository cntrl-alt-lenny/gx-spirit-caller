#include "../game/ov000_story.h"

int Ov000_HasTextLeft(void) {
    return Text_IsFinished(&data_ov000_021c7690) == 0;
}
