#include "../game/ov000_story.h"

void Ov000_SendPortraitPalettes(void) {
    u32 i;

    for (i = 0; i < PORTRAITS; i++) {
        Ov000_SendPortraitColours(&gOv000_Portraits[i]);
    }
}
