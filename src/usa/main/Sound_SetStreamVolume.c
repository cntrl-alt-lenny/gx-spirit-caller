#include "../game/sound_playback.h"
#include "../game/sound_stream.h"
#include "../game/sound.h"

void Sound_SetStreamVolume(SoundStreamPlayer *player, int volume, unsigned short frames) {
    if (player == 0) {
        return;
    }
    Sound_StartRamp(&player->volume, volume, frames);
}
