#include "../game/sound_playback.h"
#include "../game/sound_state.h"

extern void Sound_StopAndRestore(struct SoundEntry *entry, int frames);

/* Counts the effects with this id that wait to be started. With idArg, returns 1 when they reach the
 * limit of the definition; else stops those past the limit, and the entry takes over the volume of a
 * louder one. */
int Sound_ApplyPlayLimit(SoundEntry *self, int idArg) {
    unsigned int i;
    unsigned int id;
    int limit;
    int result;
    SoundEntry *e;

    id = idArg;
    if (idArg == 0) {
        id = self->id;
    }

    limit = (gSound.defs[(unsigned short)id].limit & 0xf) + 1;

    result = 0;
    for (i = 0, e = gSoundEntries; i < SOUND_ENTRIES; i++, e++) {
        if (e->number < 0) {
            continue;
        }
        if (e->id != id) {
            continue;
        }
        if (!(e->state & SOUND_STARTING)) {
            continue;
        }
        if (!(e->id & SOUND_ID_EFFECT) || e == self) {
            continue;
        }

        limit--;
        if (limit > 0) {
            continue;
        }

        if (idArg != 0) {
            return 1;
        }

        result = 1;
        if (e->volume > self->volume) {
            Sound_SetVolume((int)self, e->volume, 0);
        }
        Sound_StopAndRestore(e, -1);
    }

    return result;
}
