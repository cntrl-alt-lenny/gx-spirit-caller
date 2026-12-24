/* What was not drawn yet of the text is forgotten. */
#include "../game/ov000_story.h"

void Ov000_DropRestOfText(void) {
    gOv000_Story.window.textState.rest = 0;
}
