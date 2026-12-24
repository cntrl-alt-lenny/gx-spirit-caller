/* Which picture is loaded. */
#include "../game/ov000_story.h"

void Ov000_GetBackground(int *variant, int *picture, int *partOfDay, int *effect) {
    *variant = gOv000_Story.background.loadedVariant;
    *picture = gOv000_Story.background.loadedPicture;
    *partOfDay = gOv000_Story.background.loadedPartOfDay;
    *effect = gOv000_Story.background.loadedEffect;
}
