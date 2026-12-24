#include "../game/ov000_story.h"

void Ov000_SetBackground(int variant, int picture, int partOfDay) {
    Ov000_LoadBackgroundNow(variant, picture, partOfDay);
    gOv000_Story.background.variant = (u8)variant;
    gOv000_Story.background.picture = (u8)picture;
    gOv000_Story.background.partOfDay = (u8)partOfDay;
}
