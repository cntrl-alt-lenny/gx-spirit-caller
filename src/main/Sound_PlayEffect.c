#include "game/sound_state.h"
#include "game/scene2d.h"

extern unsigned int Sound_NormaliseSoundId(unsigned int a);
struct SoundEntry;
extern struct SoundEntry *Sound_PreparePlaybackEntry(int id, int slot, int fadeFrames, int options);

struct SoundEntry *Sound_PlayEffect(int sound, int slot, int fadeFrames, int options) {
    if ((gSound.flags & SOUND_STATE_ENABLED) == 0) {
        return 0;
    }
    return Sound_PreparePlaybackEntry(Sound_NormaliseSoundId(sound) | SOUND_ID_EFFECT, slot,
        fadeFrames, options | (SOUND_LOAD_IF_SPACE | SOUND_LOAD_PRIORITY));
}
