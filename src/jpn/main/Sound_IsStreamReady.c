#include "../game/sound.h"

/* Whether the player is ready: Sound_UpdatePlayback waits for this before it starts a stream. */
int Sound_IsStreamReady(SoundStreamPlayer *player) {
    return player->isReady != 0;
}
