/* A key or the pen while a text is in the window: the rest comes faster, a letter in every frame,
 * or, when it is complete, the window no longer waits. */
#include "../game/ov000_story.h"

void Ov000_ReadTextKeys(void) {
    StoryWindow *window = &data_ov000_021c74e4;

    if (!(gKeys.pressed & KEY_A) && !Touch_IsPressed()) {
        return;
    }
    if (window->waitsForKey && !window->hurry) {
        if (Text_IsFull(&window->textState) || Text_IsFinished(&window->textState)) {
            if (!window->fingerShown) {
                PLAY_SOUND(SOUND_NEXT);
            }
        }
    }
    window->hurry = 1;
    if (Text_IsFinished(&window->textState)) {
        window->waitsForKey = 0;
    }
}
