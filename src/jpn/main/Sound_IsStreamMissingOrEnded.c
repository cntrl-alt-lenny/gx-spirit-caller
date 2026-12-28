#include "../game/sound.h"

int Sound_IsStreamMissingOrEnded(SoundStreamPlayer *player) {
    if (player == 0 || (player->flags & SOUND_STREAM_ENDED) != 0) {
        return 1;
    }
    return 0;
}
