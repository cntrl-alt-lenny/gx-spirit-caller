#include "../game/sound_commands.h"
#include <nitro/snd.h>

void SND_ResetMasterPan(void) {
    PushCommand_impl(24, -1, 0, 0, 0);
}
