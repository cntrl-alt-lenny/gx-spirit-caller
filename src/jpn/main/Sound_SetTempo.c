#include "../game/sequence_player.h"
#include "../game/sound_playback.h"
#include "../game/sound_state.h"

/* Only for a sequence. One that has not started yet gets the tempo when it does. */
int Sound_SetTempo(int id, int v) {
    SoundEntry *entry = Sound_FindEntry(id);

    if (entry == 0) {
        return 0;
    }
    if (SOUND_ID_KIND(entry->id) != SOUND_KIND_SEQUENCE) {
        return 0;
    }

    entry->speed = (unsigned short)v;
    if (!(entry->state & (SOUND_WAITING | SOUND_STARTING))) {
        Snd_SetTempoRatio(&entry->sequence, v);
    }
    return 1;
}
