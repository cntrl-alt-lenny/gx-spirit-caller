#include "../game/ov000_story.h"

void Ov000_ClearBlockList(void) {
    Fill32(0, &gOv000_BlockList, sizeof(gOv000_BlockList));
}
