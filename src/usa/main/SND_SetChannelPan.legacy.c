#include "../game/sound_commands.h"
#include <nitro/snd.h>

void SND_SetChannelPan(int channels, int pan) {
    PushCommand_impl(21, channels, pan, 0, 0);
}
