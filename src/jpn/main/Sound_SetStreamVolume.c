#include "../game/sound.h"

extern void Sound_StartRamp(struct SoundRamp *obj, int target, int frames);

void Sound_SetStreamVolume(SoundStreamPlayer *player, int volume, unsigned short frames) {
    if (player == 0) {
        return;
    }
    Sound_StartRamp(&player->volume, volume, frames);
}
