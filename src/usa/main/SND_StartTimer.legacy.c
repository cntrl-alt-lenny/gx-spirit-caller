#include "../game/sound_commands.h"
#include <nitro/snd.h>

void SND_StartTimer(int channels, int capture, int alarms, int commandArg) {
    PushCommand_impl(12, channels, capture, alarms, commandArg);
}
