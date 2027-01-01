#include "game/sequence_player.h"
#include "game/sound_capture.h"
#include "game/sound_load.h"
#include "game/sound_playback.h"
#include "game/library_objects.h"

#include "game/sound_state.h"

extern void Sound_DoNothing(void);
extern void Sound_StopEntryStream(struct SoundStreamPlayer **p, int fadeFrames);

/* Stops the entry: at once with 0 frames or when it has not started or is paused, else after a
 * fade of that many frames. */
void Sound_StopEntry(SoundEntry *entry, int frames) {
    int kind;

    if (entry->number < 0) {
        return;
    }
    if (entry->flags & (SOUND_STARTING | SOUND_UNK_2 | SOUND_PAUSED)) {
        frames = 0;
    }
    entry->flags &= ~(SOUND_SUSPENDED | SOUND_PAUSE_REQUEST | SOUND_RESUME_REQUEST | SOUND_PAUSING |
                      SOUND_UNK_2 | SOUND_PAUSED);
    kind = SOUND_ID_KIND(entry->id);
    if (frames == 0) {
        switch (kind) {
        case SOUND_KIND_SEQUENCE:
            NNS_SndPlayerStopSeq(&entry->sequence, 0);
            NNS_SndHandleReleaseSeq(&entry->sequence);
            Sound_FlushCommandsAndWait();
            Sound_ReleaseEntryData(entry);
            break;
        case SOUND_KIND_SEQUENCE_ARCHIVE_3:
            NNS_SndPlayerStopSeq(&entry->sequence, 0);
            NNS_SndHandleReleaseSeq(&entry->sequence);
            Sound_FlushCommandsAndWait();
            Sound_ReleaseEntryData(entry);
            break;
        case SOUND_KIND_SEQUENCE_ARCHIVE:
            NNS_SndPlayerStopSeq(&entry->sequence, 0);
            NNS_SndHandleReleaseSeq(&entry->sequence);
            Sound_FlushCommandsAndWait();
            Sound_ReleaseEntryData(entry);
            break;
        case SOUND_KIND_STREAM:
            Sound_StopEntryStream(&entry->stream, 0);
            Sound_ReleaseEntryData(entry);
            break;
        case SOUND_KIND_WAVE:
            NNS_SndWaveOutStop(entry->handle);
            NNS_SndWaveOutFreeChannel(entry->handle);
            Snd_WaitForChannelStop(entry->handle);
            break;
        }
        Sound_UpdateEntryOrder(entry, 1);
        entry->number = -1;
        entry->load = 0;
        entry->slot = entry->sameOrder = -1;
        entry->rangeOrder = -1;
        entry->requestedIndex = 0;
        entry->id = 0;
        entry->flags = 0;
        entry->vowData = (void *)(entry->link = 0);
        Sound_UpdateCurrentMusicSlot();
        Sound_DoNothing();
    } else {
        entry->flags |= SOUND_STOPPING;
        switch (kind) {
        case SOUND_KIND_SEQUENCE:
        case SOUND_KIND_SEQUENCE_ARCHIVE:
        case SOUND_KIND_SEQUENCE_ARCHIVE_3:
            NNS_SndPlayerStopSeq(&entry->sequence, frames);
            Snd_SetChannelPriority(&entry->sequence, 0);
            break;
        case SOUND_KIND_STREAM:
            Sound_StopEntryStream(&entry->stream, frames);
            break;
        case SOUND_KIND_WAVE:
            Sound_StartLinearRamp(&entry->waveVolume, 0, frames);
            break;
        }
    }
}
