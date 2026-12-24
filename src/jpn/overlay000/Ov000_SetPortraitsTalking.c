#include "../game/ov000_story.h"

void Ov000_SetPortraitsTalking(int portraits, int talking) {
    Portrait *portrait = gOv000_Portraits;
    int i;

    for (i = 0; i < PORTRAITS; portrait++, i++) {
        if (portraits & (1 << i)) {
            Ov000_SetPortraitTalking(portrait, talking);
        }
    }
}
