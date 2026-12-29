#include "../game/sound_state.h"

extern char gSoundEntries_Last[];

unsigned int Sound_NormaliseSoundId(unsigned int id) {
    unsigned int kind;

    if (id & SOUND_ID_FULL) {
        return id;
    }
    if (id > 0xffff) {
        if (id < (unsigned int)gSoundEntries || id > (unsigned int)gSoundEntries_Last) {
            return 0;
        }
        return ((SoundEntry *)id)->id;
    }
    kind = gSound.defs[id].kind & 0xf;
    if (id < gSound.effectEnd && id >= gSound.musicCount) {
        id |= SOUND_ID_EFFECT;
        if (gSound.defs[(unsigned short)id].flags & SOUND_DEF_MARKED) {
            id |= SOUND_ID_MARKED;
        }
    }
    return id | SOUND_ID_FULL | (kind << 20);
}
