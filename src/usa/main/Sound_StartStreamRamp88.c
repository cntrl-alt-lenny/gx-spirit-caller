#include "../game/sound.h"

extern void Sound_StartRamp(struct SoundRamp *obj, int target, int frames);

void Sound_StartStreamRamp88(SoundStreamPlayer *player, int target, int frames) {
    if (player == 0) {
        return;
    }
    Sound_StartRamp(&player->fade, target, frames);
}
