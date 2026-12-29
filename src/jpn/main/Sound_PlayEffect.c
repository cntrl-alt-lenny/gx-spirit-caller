#include "../game/sound_state.h"
#include "../game/scene2d.h"

extern unsigned int Sound_NormaliseSoundId(unsigned int a);
struct SoundEntry;
extern struct SoundEntry *Sound_PreparePlaybackEntry(int id, int slot, int fadeFrames, int options);

struct SoundEntry *Sound_PlayEffect(int sound, int slot, int value, int flags) {
    if ((gSound.flags & 0x4000) == 0) {
        return 0;
    }
    return Sound_PreparePlaybackEntry(Sound_NormaliseSoundId(sound) | 0x1000000, slot, value, flags | 0x1400);
}
