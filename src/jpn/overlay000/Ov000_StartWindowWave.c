/* The window shakes from side to side for `frames` frames, less and less; `width` is in pixels. */
#include "../game/ov000_story.h"

void Ov000_StartWindowWave(int width, int frames) {
    gOv000_Story.window.waveWidth = width;
    gOv000_Story.window.wave = 255;
    gOv000_Story.window.waveStep = 255 / frames;
}
