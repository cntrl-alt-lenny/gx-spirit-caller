/* The sound of the cursor; both kinds are the same one. */
#include "../game/ov000_story.h"

void Ov000_PlayCursorSound(void) {
    switch (gOv000_Story.window.cursorSounds) {
    case 1:
        PLAY_SOUND(SOUND_CURSOR);
        break;
    default:
        PLAY_SOUND(SOUND_CURSOR);
        break;
    }
}
