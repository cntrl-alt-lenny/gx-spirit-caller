#include "game/sound_threads.h"
#include "game/sequence_player.h"
#include "game/sound_playback.h"
#include "game/sound_mutexes.h"

#include <nitro/os_sync.h>
#include <nitro/os_thread.h>

#include "game/sound_state.h"

void Sound_ResetState(void) {
    int i;
    CategoryVolume *category;
    SoundEntry *entry;

    gSound.duckCount = 0;
    gSound.loaderMutexWanted = 0;
    gSound.currentMusic = -1;
    for (i = 0; i < SOUND_MUSIC_ENTRIES; i++) {
        gSound_MusicEntries[i] = 0;
    }
    category = gSoundCategoryVolumes;
    for (i = 0; i < SOUND_CATEGORY_COUNT; i++, category++) {
        Sound_SetFaderValue(&category->ramp, SOUND_VOLUME_MAX);
        gSoundCategoryVolumes[i].scale = 127;
    }
    entry = gSoundEntries;
    for (i = 0; i < SOUND_ENTRIES; i++, entry++) {
        entry->id = 0;
        entry->number = entry->slot = entry->sameOrder = -1;
        entry->rangeOrder = -1;
        Snd_ClearHandle(&entry->sequence);
        entry->handle = 0;
    }
    Sound_ClearListenerFlags();
    OS_InitMutex(&gSoundLoaderMutex);
    OS_InitMutex(&gSoundStreamMutex);
    OS_InitMutex(&gSoundMutex0);
    OS_InitMutex(&gSoundMutex3);
    gSound.pendingFrames = 0;
    gSound.frameCount = 0;
    gSoundCaptureSettings.effect = -1;
    Sound_SetRandomSeed(0x55555555);
}
