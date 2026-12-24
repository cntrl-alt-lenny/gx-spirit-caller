/* The effect of picture 0x33. */
#include "../game/ov000_story.h"

void Ov000_StartSwingingEffect(void) {
    gOv000_Story.background.time = 0;
    gOv000_Story.background.effect = EFFECT_SWINGING;
}
