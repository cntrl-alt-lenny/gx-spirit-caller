#include "../game/sound_commands.h"
#include <nitro/snd.h>

void SND_LockChannel(int channels, int commandArg) {
    PushCommand_impl(26, channels, commandArg, 0, 0);
}
