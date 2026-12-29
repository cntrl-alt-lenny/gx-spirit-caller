#include "../game/sound_state.h"

/* No capture effect. Sound_InitArchiveAndHeap stores the priority; nothing seen reads it. */
SoundCaptureSettings gSoundCaptureSettings = {
    .effect = -1,
    .pad02 = 0,
    .priority = -1,
};
