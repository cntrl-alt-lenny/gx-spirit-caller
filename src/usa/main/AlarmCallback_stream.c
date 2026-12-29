#include "../game/sound_capture.h"

struct SndStrm;

void AlarmCallback_stream(void *a) {
    StrmCallback(a, 0x1);
}
