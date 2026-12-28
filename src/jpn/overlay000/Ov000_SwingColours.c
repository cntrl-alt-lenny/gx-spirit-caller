/* One frame of a swing with Ov000_ShiftColours; a whole one takes 128 frames. */
#include "../game/ov000_story.h"

void Ov000_SwingColours(int front, int component, int from, int to) {
    Background *background = &gOv000_Story_Background;
    int phase = gOv000_Story.background.phase;

    Ov000_ShiftColours(front, component, from, to, phase);
    phase += FX(2);
    if (phase > FX(255)) {
        phase -= FX(255);
    }
    background->phase = phase;
}
