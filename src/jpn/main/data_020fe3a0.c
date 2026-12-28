#include "../game/sound_state.h"

/* No capture effect. Sound_InitArchiveAndHeap stores the priority; nothing seen reads it. */
SoundCaptureSettings data_020fe3a0 = {
    .effect = -1,
    .pad02 = 0,
    .priority = -1,
};
