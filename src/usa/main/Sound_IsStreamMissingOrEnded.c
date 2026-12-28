#include "../game/sound.h"

int Sound_IsStreamMissingOrEnded(SoundStreamPlayer *arg0) {
    if (arg0 == 0 || (arg0->flags & 0x800) != 0) {
        return 1;
    }
    return 0;
}
