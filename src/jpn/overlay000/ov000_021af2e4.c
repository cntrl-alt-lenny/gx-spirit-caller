/* Sets a bit that nothing known reads. */
#include "../game/ov000_story.h"

void Ov000_SetWindowFlag13(u32 value) {
    gOv000_Story.window.unk274_13 = value;
}
