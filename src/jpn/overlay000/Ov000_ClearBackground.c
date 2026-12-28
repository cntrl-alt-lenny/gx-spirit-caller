#include <nitro/mi.h>

#include "../game/ov000_story.h"

void Ov000_ClearBackground(void) {
    Fill32(0, &gOv000_Story_Background, sizeof(Background));
}
