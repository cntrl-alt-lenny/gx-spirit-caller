#include "../game/sound_playback.h"
#include "../game/sound_stream.h"
#include "../game/sound.h"

void Sound_StartStreamRamp88(SoundStreamPlayer *player, int target, int frames) {
    if (player == 0) {
        return;
    }
    Sound_StartRamp(&player->fade, target, frames);
}
