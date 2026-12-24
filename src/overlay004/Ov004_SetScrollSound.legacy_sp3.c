#include "ov004_wifi.h"

#define ALL_TRACKS 0xffff

/* The sound of dragging is louder and higher the faster the thumb moves. */
void Ov004_SetScrollSound(int position) {
    int distance;
    int volume;
    int pitch;

    distance = gOv004_ScrollBar->position - position;
    if (distance < 0) {
        distance = -distance;
    }
    if (distance < 2) {
        volume = 0;
    } else if (distance >= 6) {
        volume = 127;
    } else {
        volume = FX_DivS32(127, 6 - distance);
    }
    Ov004_SetSoundVolume(volume);
    if (distance < 2) {
        pitch = -256;
    } else if (distance >= 6) {
        pitch = 256;
    } else {
        pitch = FX_DivS32(512, 6 - distance) - 256;
    }
    Ov004_SetSoundPitch(ALL_TRACKS, pitch);
}
