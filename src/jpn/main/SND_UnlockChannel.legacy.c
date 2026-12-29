#include "../game/sound_commands.h"
#include <nitro/snd.h>

void SND_UnlockChannel(int channels, int commandArg) {
    PushCommand_impl(27, channels, commandArg, 0, 0);
}
