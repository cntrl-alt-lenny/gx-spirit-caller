#include "../game/sound_commands.h"

void SND_SetPlayerVolume(int player, int volume) {
    SNDi_SetPlayerParam(player, 6, volume, 2);
}
