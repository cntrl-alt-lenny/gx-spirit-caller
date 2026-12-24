/* Asks for another picture; Ov000_UpdateBackground starts the change. */
#include "../game/ov000_story.h"

void Ov000_ChangeBackground(int variant, int picture, int partOfDay) {
    Background *background = &data_ov000_021c74b4;

    if (picture == gOv000_Story.background.nextPicture && variant == background->nextVariant
        && background->nextPartOfDay == partOfDay) {
        return;
    }
    background->nextVariant = (u8)variant;
    background->nextPicture = (u8)picture;
    background->nextPartOfDay = (u8)partOfDay;
}
