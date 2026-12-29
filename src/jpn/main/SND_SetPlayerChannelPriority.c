#include "../game/sound_commands.h"

void SND_SetPlayerChannelPriority(int a, int b) {
    SNDi_SetPlayerParam(a, 4, b, 1);
}
