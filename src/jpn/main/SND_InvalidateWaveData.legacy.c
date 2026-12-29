#include "../game/sound_commands.h"
#include <nitro/snd.h>

void SND_InvalidateWaveData(int start, int end) {
    PushCommand_impl(32, start, end, 0, 0);
}
