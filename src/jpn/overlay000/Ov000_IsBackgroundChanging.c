/* Does the picture change, or does a wipe run? */
#include "../game/ov000_story.h"

int Ov000_IsBackgroundChanging(void) {
    Background *background = &data_ov000_021c74b4;
    return gOv000_Story.background.change != CHANGE_NONE || background->wipeTime != 0;
}
