#include "game/sound_load.h"
#include "game/sound.h"

SoundStreamPlayer *Sound_GetStream(int index) {
    return &gSoundStreamPlayers[index];
}
