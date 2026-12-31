#include "../game/sound_playback.h"
#include "../game/sound_state.h"

/* The sound to start along with `music`: `link`, or if that is negative the one the definition of
 * a sequence names in `param`. A negative `link` stays as it is for other music. 0xff means none
 * and is returned as -1, also when `link` itself is 0xff. */
int Sound_GetMusicLink(int music, int link) {
    int result = link;

    if (link < 0) {
        unsigned int id = Sound_NormaliseSoundId(music);

        if ((id & SOUND_ID_EFFECT) == 0 && SOUND_ID_KIND(id) == SOUND_KIND_SEQUENCE) {
            SoundDef *def = &gSound.defs[(unsigned short)id];

            result = def->param;
        }
    }
    if (result == 0xff) {
        result = -1;
    }
    return result;
}
