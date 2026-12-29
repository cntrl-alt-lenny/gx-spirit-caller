#include "../game/sound_commands.h"
#include <nitro/snd.h>

void SND_SetTrackAllocatableChannel(int player, int tracks, int channels) {
    PushCommand_impl(9, player, tracks, channels, 0);
}
