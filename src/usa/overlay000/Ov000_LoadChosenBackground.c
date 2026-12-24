#include "../game/ov000_story.h"

void Ov000_LoadChosenBackground(void) {
    Ov000_LoadBackground(gOv000_Story.background.variant, gOv000_Story.background.picture,
        gOv000_Story.background.partOfDay);
}
