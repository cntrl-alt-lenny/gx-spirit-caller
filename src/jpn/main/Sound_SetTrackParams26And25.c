#include "../game/sequence_player.h"
#include "../game/sound_playback.h"
#include "../game/sound_state.h"

int Sound_SetTrackParams26And25(int id, int param26, int param25) {
    SoundEntry *entry = Sound_FindEntry(id);

    if (entry == 0) {
        return 0;
    }
    if (SOUND_ID_KIND(entry->id) == SOUND_KIND_STREAM) {
        return 0;
    }
    if (param26 >= 0) {
        entry->trackParam26 = param26;
        if (!(entry->state & (SOUND_WAITING | SOUND_STARTING))) {
            Snd_SetHandleTrackParam26(&entry->sequence, 0xffff, param26);
        }
    }
    if (param25 >= 0) {
        entry->trackParam25 = param25;
        if (!(entry->state & (SOUND_WAITING | SOUND_STARTING))) {
            Snd_SetHandleTrackParam25(&entry->sequence, 0xffff, param25);
        }
    }
    return 1;
}
