#include "../game/sequence_player.h"
#include "../game/sound_capture.h"
#include "../game/sound_playback.h"
#include "../game/sound_state.h"

/* Sound_ComputeEntryVolume  the volume to give the player */

struct SoundStreamPlayer;
extern void Sound_SetStreamVolume(struct SoundStreamPlayer *player, int volume,
        unsigned short frames);

/* Stores the volume and applies it over `frames`. Waves ramp it themselves; other sounds that are
 * still waiting or starting only store it. */
void Sound_SetEntryVolume(SoundEntry *entry, int volume, unsigned short frames) {
    entry->volume = (unsigned char)volume;
    int kind = SOUND_ID_KIND(entry->id);
    if (kind == SOUND_KIND_WAVE) {
        int result = Sound_ComputeEntryVolume(entry);
        Sound_StartLinearRamp(&entry->waveVolume, result, frames);
        if (frames != 0) {
            return;
        }
        NNS_SndWaveOutSetVolume(entry->handle, result);
        return;
    }
    if (entry->state & (SOUND_WAITING | SOUND_STARTING)) {
        return;
    }
    if (kind == SOUND_KIND_STREAM) {
        int streamVolume = Sound_ComputeEntryVolume(entry);
        Sound_SetStreamVolume(entry->stream, streamVolume, frames);
        return;
    }
    int playerVolume = Sound_ComputeEntryVolume(entry);
    NNS_SndPlayerMoveVolume(&entry->sequence, playerVolume, frames);
}
