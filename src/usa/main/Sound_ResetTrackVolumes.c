#include "../game/track_ramps.h"
#include "../game/sound_ramp.h"
#include "../game/sound_playback.h"
#include "../game/sound.h"

void Sound_ResetTrackVolumes(unsigned int idx) {
    SoundTrackRamps *ramps = &gSoundTrackFades[idx];

    ramps->activeMask = 0;
    ramps->unk2 = 0;
    for (idx = 0; idx < 16; idx++) {
        Sound_InitTrackFade(&ramps->track[idx], 0x7f);
    }
}
