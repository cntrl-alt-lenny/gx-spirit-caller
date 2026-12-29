#include "../game/sound_playback.h"
#include "../game/sound_state.h"

typedef struct {
    unsigned short value;
    char pad[sizeof(CategoryVolume) - sizeof(unsigned short)];
} CategoryScale;

extern int Div(int num, int denom);
extern CategoryScale gSoundCategoryVolumes_Scale[];

int Sound_ComputeEntryVolume(SoundEntry *entry) {
    int category = 0;
    int volume;

    if (entry->id & SOUND_ID_EFFECT) {
        category = 1;
        if (entry->id & SOUND_ID_MARKED) {
            category = 2;
        }
    }
    if (entry->pauseVolume == 0) {
        return 0;
    }
    volume = Div(entry->volume * entry->volumeScale, 127);
    volume = Div(volume * (gSoundCategoryVolumes[category].ramp.current >> 8), 127);
    return Div(volume * gSoundCategoryVolumes_Scale[category].value, 127);
}
