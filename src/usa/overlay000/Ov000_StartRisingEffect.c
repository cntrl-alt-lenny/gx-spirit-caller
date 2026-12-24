/* The effect of picture 0x40. */
#include "../game/ov000_story.h"

void Ov000_StartRisingEffect(void) {
    gOv000_Story.background.time = 0;
    gOv000_Story.background.effect = EFFECT_RISING;
}
