#include <nitro/os_sync.h>
#include <nitro/os_thread.h>

#include "../game/sound_state.h"

typedef struct { SoundRamp ramp; short volume; short pad; } CategoryVolume;
extern CategoryVolume gSoundCategoryVolumes[3];
extern OSMutex gSoundLoaderMutex, gSoundStreamMutex, data_0219b274, data_0219b2bc;
extern void Sound_SetFaderValue(SoundRamp *ramp, int value);
extern void func_0203875c(void);
extern void func_020388a0(int arg);
extern void Snd_ClearHandle(int *p);

void Sound_ResetState(void) {
    int i;
    CategoryVolume *category;
    SoundEntry *entry;

    gSound.duckCount = 0;
    gSound.unk48 = 0;
    gSound.currentMusic = -1;
    for (i = 0; i < SOUND_MUSIC_ENTRIES; i++) {
        gSound_MusicEntries[i] = 0;
    }
    category = gSoundCategoryVolumes;
    for (i = 0; i < 3; i++, category++) {
        Sound_SetFaderValue(&category->ramp, 127);
        gSoundCategoryVolumes[i].volume = 127;
    }
    entry = gSoundEntries;
    for (i = 0; i < SOUND_ENTRIES; i++, entry++) {
        entry->id = 0;
        entry->number = entry->slot = entry->sameOrder = -1;
        entry->rangeOrder = -1;
        Snd_ClearHandle((int *)&entry->handle);
        entry->handle = 0;
    }
    func_0203875c();
    OS_InitMutex(&gSoundLoaderMutex);
    OS_InitMutex(&gSoundStreamMutex);
    OS_InitMutex(&data_0219b274);
    OS_InitMutex(&data_0219b2bc);
    gSound.pendingFrames = 0;
    gSound.frameCount = 0;
    data_020fe3a0.effect = -1;
    func_020388a0(0x55555555);
}
